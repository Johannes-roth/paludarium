#!/usr/bin/env python3
"""Checks the heartbeat output in main/control_loop.cpp (#389, #394).

Run by ctest (CMakeLists.txt in this folder), or alone:
    python3 src/firmware/test/heartbeat_rmt_test.py

The hardware side has no unit test of its own, but a few of its lines decide
whether a pulse can wait in the RMT driver and go out late, closer than
100 ms to the next one (WD-01): then the row breaks (WD-04) and the watchdog
intervenes for nothing. ESP-IDF itself suggests raising the depth of the
queue when a pulse is refused ("please consider increasing
trans_queue_depth"). This test reads the source text and stops when:
- the queue of the RMT channel holds more than one transaction,
- the channel is opened anywhere but in the task of the loop (its interrupt
  must run on the core of the loop), or that task is not pinned to the
  second core (#394),
- send_pulse() reports a pulse as sent without rmt_transmit() returning
  ESP_OK, or rmt_transmit() may block or loop.
It reads text, not the compiled code: it knows these lines only in the form
they have now.
"""

import re
import sys
import unittest
from pathlib import Path

SOURCE = Path(__file__).resolve().parent.parent / "main" / "control_loop.cpp"


def function_body(text, signature):
    """The text between the braces of the first function with this signature,
    None if there is none."""
    start = text.find(signature)
    if start < 0:
        return None
    brace = text.find("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace + 1:i]
    return None


def check(text):
    """The list of errors, empty when every point holds."""
    errors = []
    depths = re.findall(r"\btrans_queue_depth\s*=\s*(\w+)", text)
    if depths != ["1"]:
        errors.append(f"#389: trans_queue_depth must be set once, to 1 (found {depths}): "
                      "a deeper queue lets a pulse go out late")

    opens = len(re.findall(r"\bthe_heartbeat\.open\(\)", text))
    loop_task = function_body(text, "void loop_task(")
    if opens != 1 or loop_task is None or "the_heartbeat.open()" not in loop_task:
        errors.append("#389: the_heartbeat.open() must be called once, in loop_task(), "
                      "so that the interrupt of the channel runs on the core of the loop")

    # #394: open() in loop_task helps only while that task runs on the second
    # core, the one its interrupt is then bound to.
    created = re.findall(r"xTaskCreatePinnedToCore\(\s*loop_task\s*,([^;]*?)\)\s*!=", text)
    if len(created) != 1 or created[0].split(",")[-1].strip() != "1":
        errors.append("#394: the task of the loop must be created once with "
                      "xTaskCreatePinnedToCore(loop_task, ..., 1): pinned to the second core")

    send = function_body(text, "bool send_pulse() override")
    if send is None:
        errors.append("#389: send_pulse() not found")
    else:
        returns = re.findall(r"\breturn\b[^;]*;", send)
        sent = [r for r in returns if "rmt_transmit(" in r]
        others = [r for r in returns if "rmt_transmit(" not in r]
        if len(sent) != 1 or not re.search(r"rmt_transmit\(.*\)\s*==\s*ESP_OK\s*;", sent[0]):
            errors.append("#389: send_pulse() must return rmt_transmit(...) == ESP_OK")
        if any(not re.fullmatch(r"return\s+false\s*;", r) for r in others):
            errors.append("#389: send_pulse() may report true only through rmt_transmit()")
        if not re.search(r"queue_nonblocking\s*=\s*1\b", send):
            errors.append("#389: queue_nonblocking must be 1: the cycle never waits for the driver")
        if not re.search(r"loop_count\s*=\s*0\b", send):
            errors.append("FW-S06: loop_count must be 0: one pulse per call, never a loop")
    return errors


def open_in_start(text):
    """Adds a call of open() at the top of start(), whatever its parameters."""
    moved, count = re.subn(r"(void start\([^)]*\) \{)", r"\1\n  the_heartbeat.open();", text,
                           count=1)
    assert count == 1, "start() not found"
    return moved


class HeartbeatRmtTest(unittest.TestCase):
    def setUp(self):
        self.text = SOURCE.read_text(encoding="utf-8")

    def test_the_real_file_passes(self):
        self.assertEqual(check(self.text), [])

    def broken(self, old, new):
        self.assertIn(old, self.text)
        return check(self.text.replace(old, new, 1))

    def test_deeper_queue_is_found(self):
        errors = self.broken("trans_queue_depth = 1", "trans_queue_depth = 2")
        self.assertTrue(any("trans_queue_depth" in e for e in errors))

    def test_open_outside_the_loop_task_is_found(self):
        moved = self.text.replace("if (!the_heartbeat.open()) print_failed(\"open\");", "", 1)
        moved = open_in_start(moved)
        self.assertTrue(any("loop_task" in e for e in check(moved)))

    def test_second_open_is_found(self):
        doubled = open_in_start(self.text)
        self.assertTrue(any("loop_task" in e for e in check(doubled)))

    def test_pulse_reported_without_rmt_is_found(self):
        send = function_body(self.text, "bool send_pulse() override")
        fake = send.replace("== ESP_OK;", "== ESP_OK || true;", 1)
        self.assertTrue(check(self.text.replace(send, fake, 1)))
        always = send.replace("if (!open_) return false;", "if (!open_) return true;", 1)
        self.assertTrue(check(self.text.replace(send, always, 1)))

    def test_loop_task_not_pinned_to_the_second_core_is_found(self):
        for other in ("tskNO_AFFINITY", "0"):
            errors = self.broken("kPriority, nullptr, 1) !=", f"kPriority, nullptr, {other}) !=")
            self.assertTrue(any("second core" in e for e in errors), other)
        moved = self.text.replace("xTaskCreatePinnedToCore(loop_task", "xTaskCreate(loop_task", 1)
        self.assertTrue(any("second core" in e for e in check(moved)))

    def test_blocking_or_looping_transmit_is_found(self):
        self.assertTrue(self.broken("queue_nonblocking = 1", "queue_nonblocking = 0"))
        self.assertTrue(self.broken("loop_count = 0", "loop_count = -1"))


if __name__ == "__main__":
    unittest.main(argv=sys.argv[:1] + sys.argv[1:], verbosity=1)
