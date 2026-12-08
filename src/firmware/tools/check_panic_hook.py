#!/usr/bin/env python3
"""Checks in the built firmware that every panic passes the hook of FW-S60.

FW-S60 (E233): the linker sends every call of ESP-IDF's esp_panic_handler to
__wrap_esp_panic_handler in main/matrix.cpp, which switches the matrix dark
and then calls the real handler. A change that drops the linker lines of
main/CMakeLists.txt or the call of the hook still builds without a warning;
only a breadboard test would find it (#301). This script runs after every
link (CMakeLists.txt) and stops the build when, in the disassembly of the ELF:

- the hook __wrap_esp_panic_handler is missing,
- it does not call matrix::hold_oe_high_on_panic, and that before the real
  esp_panic_handler (which halts or restarts and never returns),
- ESP-IDF's panic_handler does not call the hook,
- anything other than the hook calls esp_panic_handler directly.

It does not check what the hook writes to the registers: that the matrix gets
dark is shown on the breadboard (FW-S60, key `p` of the display test).

The order is that of the first reference of each symbol in the wrapper. If a
later compiler inlines hold_oe_high_on_panic or loads the address of the real
handler before the call of the hook, the check fails although the hook may
be fine: then look at the disassembly and adapt the check, never drop it.

Usage: check_panic_hook.py <objdump> <elf>
"""

import re
import subprocess
import sys

HOOK = "__wrap_esp_panic_handler"
REAL = "esp_panic_handler"
CALLER = "panic_handler"
DARK = "_ZN6matrix21hold_oe_high_on_panicEv"  # matrix::hold_oe_high_on_panic()

# "40376a80 <__wrap_esp_panic_handler>:" starts a function.
FUNCTION = re.compile(r"^[0-9a-f]+ <([^>]+)>:$")
# A reference in an instruction: "call8 40376a20 <name>" or, for a call over
# a register, the literal "l32r a8, ... (42013bc0 <name>)".
REFERENCE = re.compile(r"[0-9a-f]+ <([^>+]+)>")


def references(disassembly):
    """Maps every function to the symbols its instructions name, in order."""
    result = {}
    current = None
    for line in disassembly.splitlines():
        start = FUNCTION.match(line)
        if start:
            current = start.group(1)
            result.setdefault(current, [])
            continue
        if current is None or ":\t" not in line:
            continue
        instruction = line.split(":\t", 1)[1]
        result[current].extend(REFERENCE.findall(instruction))
    return result


def check(refs):
    """Returns the list of errors, empty when the hook is in place."""
    errors = []
    if HOOK not in refs:
        return [f"{HOOK} is not in the firmware: the matrix stays lit on a panic"]
    if DARK not in refs[HOOK]:
        errors.append(f"{HOOK} does not call matrix::hold_oe_high_on_panic")
    if REAL not in refs[HOOK]:
        errors.append(f"{HOOK} does not call the real {REAL}")
    if DARK in refs[HOOK] and REAL in refs[HOOK] and \
            refs[HOOK].index(REAL) < refs[HOOK].index(DARK):
        errors.append(f"{HOOK} calls the real {REAL} before the hook: the hook never runs")
    if CALLER not in refs:
        errors.append(f"{CALLER} of ESP-IDF not found: check where the panic starts now")
    elif HOOK not in refs[CALLER]:
        errors.append(f"{CALLER} does not call {HOOK} (linker option --wrap missing?)")
    bypass = sorted(f for f, r in refs.items() if REAL in r and f != HOOK)
    if bypass:
        errors.append(f"{REAL} is called without the hook by: {', '.join(bypass)}")
    return errors


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    objdump, elf = sys.argv[1], sys.argv[2]
    disassembly = subprocess.run([objdump, "-d", elf], check=True, capture_output=True,
                                 text=True).stdout
    errors = check(references(disassembly))
    for error in errors:
        print(f"FW-S60 panic hook: {error}", file=sys.stderr)
    if errors:
        sys.exit(1)
    print(f"FW-S60 panic hook: every panic passes {HOOK}")


if __name__ == "__main__":
    main()
