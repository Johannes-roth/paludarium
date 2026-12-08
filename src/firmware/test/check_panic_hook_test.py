#!/usr/bin/env python3
"""Tests of tools/check_panic_hook.py on small disassemblies (FW-S60, #301).

Run by ctest (CMakeLists.txt in this folder), or alone:
    python3 src/firmware/test/check_panic_hook_test.py

One case per message of the check, plus the good case, which has the shape of
the real disassembly of ESP-IDF 6.0.2: panic_handler loads the address of the
wrapper as a literal, the wrapper calls the hook with call8 and the real
handler over a literal.
"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
import check_panic_hook as cph  # noqa: E402

DARK = "_ZN6matrix21hold_oe_high_on_panicEv"


def function(address, name, *body):
    lines = [f"{address} <{name}>:"]
    for i, instruction in enumerate(body):
        lines.append(f"{int(address, 16) + 3 * i:x}:\t000000        \t{instruction}")
    return "\n".join(lines) + "\n\n"


CALL_DARK = f"call8\t40376a20 <{DARK}>"
CALL_REAL = "l32r\ta8, 40374750 <_iram_text_start+0x34c> (42013bc0 <esp_panic_handler>)"
CALL_WRAP = "l32r\ta8, 420003ec <_stext+0x3cc> (40376a80 <__wrap_esp_panic_handler>)"

GOOD_WRAPPER = function("40376a80", "__wrap_esp_panic_handler",
                        "entry\ta1, 32", CALL_DARK, CALL_REAL, "callx8\ta8", "retw.n")
GOOD_CALLER = function("42002d40", "panic_handler",
                       "call8\t42013b98 <esp_panic_handler_increment_entry_count>",
                       "j\t42002d72 <panic_handler+0x32>", CALL_WRAP, "callx8\ta8")
DARK_FUNCTION = function("40376a20", DARK, "entry\ta1, 32", "retw.n")
REAL_FUNCTION = function("42013bc0", "esp_panic_handler", "entry\ta1, 48",
                         "j\t42013bd0 <esp_panic_handler+0x10>")


def errors(*parts):
    return cph.check(cph.references("".join(parts)))


class CheckPanicHook(unittest.TestCase):

    def test_FW_S60_good_firmware_passes(self):
        self.assertEqual(errors(DARK_FUNCTION, GOOD_WRAPPER, GOOD_CALLER, REAL_FUNCTION), [])

    def test_FW_S60_wrapper_missing(self):
        caller = function("42002d40", "panic_handler", CALL_REAL, "callx8\ta8")
        found = errors(DARK_FUNCTION, caller, REAL_FUNCTION)
        self.assertEqual(len(found), 1)
        self.assertIn("is not in the firmware", found[0])

    def test_FW_S60_wrapper_does_not_darken(self):
        wrapper = function("40376a80", "__wrap_esp_panic_handler", CALL_REAL, "callx8\ta8")
        found = errors(wrapper, GOOD_CALLER, REAL_FUNCTION)
        self.assertTrue(any("does not call matrix::hold_oe_high_on_panic" in e for e in found))

    def test_FW_S60_wrapper_does_not_call_real_handler(self):
        wrapper = function("40376a80", "__wrap_esp_panic_handler", CALL_DARK)
        found = errors(DARK_FUNCTION, wrapper, GOOD_CALLER, REAL_FUNCTION)
        self.assertTrue(any("does not call the real" in e for e in found))

    def test_FW_S60_real_handler_before_hook(self):
        wrapper = function("40376a80", "__wrap_esp_panic_handler",
                           CALL_REAL, "callx8\ta8", CALL_DARK)
        found = errors(DARK_FUNCTION, wrapper, GOOD_CALLER, REAL_FUNCTION)
        self.assertTrue(any("before the hook" in e for e in found))

    def test_FW_S60_panic_handler_missing(self):
        found = errors(DARK_FUNCTION, GOOD_WRAPPER, REAL_FUNCTION)
        self.assertTrue(any("panic_handler of ESP-IDF not found" in e for e in found))

    def test_FW_S60_panic_handler_bypasses_wrapper(self):
        caller = function("42002d40", "panic_handler", CALL_REAL, "callx8\ta8")
        found = errors(DARK_FUNCTION, GOOD_WRAPPER, caller, REAL_FUNCTION)
        self.assertTrue(any("does not call __wrap_esp_panic_handler" in e for e in found))
        self.assertTrue(any("without the hook by: panic_handler" in e for e in found))

    def test_FW_S60_other_function_bypasses_wrapper(self):
        other = function("42005000", "some_task", "call8\t42013bc0 <esp_panic_handler>")
        found = errors(DARK_FUNCTION, GOOD_WRAPPER, GOOD_CALLER, other, REAL_FUNCTION)
        self.assertEqual(len(found), 1)
        self.assertIn("without the hook by: some_task", found[0])

    def test_FW_S60_offset_into_handler_is_no_call(self):
        # A branch inside esp_panic_handler names "<esp_panic_handler+0x10>":
        # that is not a call from outside and must not count as a bypass.
        self.assertEqual(errors(DARK_FUNCTION, GOOD_WRAPPER, GOOD_CALLER, REAL_FUNCTION), [])
        self.assertNotIn("esp_panic_handler",
                         cph.references(REAL_FUNCTION)["esp_panic_handler"])


if __name__ == "__main__":
    unittest.main()
