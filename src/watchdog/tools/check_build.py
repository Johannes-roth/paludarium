#!/usr/bin/env python3
"""Check of the built watchdog against WD-09 and WD-13 (issue #378).

The Makefile runs it after building build/watchdog.elf; without it there is no
build/watchdog.hex. It reads the disassembly of avr-objdump and the rows of the
requirements, not the constants of the code, so a change to the code or to the
Makefile that breaks the watchdog timer or the high fuse stops the build:

- WD-13: exactly one `wdr` in the program, and it is in main() (never in an
  interrupt).
- WD-13: exactly two writes to WDTCR (I/O 0x21), right after each other, and
  they are the first writes of main() to an I/O register apart from the stack
  pointer and SREG of its start: first WDCE | WDE (the timed sequence of the
  datasheet), then WDE with the time of WD-13 and without WDIE.
- WD-09: HFUSE of the Makefile equals the high fuse built bit by bit from the
  row of WD-09 (and EESAVE from E244).

Writes through a pointer (st) are not seen; main.c writes WDTCR with out.

A review of the code and the breadboard still prove WD-13 (its row), this
check only notices when the code or the fuse value breaks later.

  check_build.py --objdump avr-objdump --elf build/watchdog.elf \
                 --hfuse 0xCD --requirements .../watchdog.md
  check_build.py --hfuse-only --hfuse 0xCD --requirements .../watchdog.md
                 (before make fuses writes them)
  check_build.py --self-test
"""

import argparse
import re
import subprocess
import sys

# ATtiny85 datasheet, WDTCR (I/O 0x21).
WDTCR_IO = 0x21
WDIE = 1 << 6
WDP3 = 1 << 5
WDCE = 1 << 4
WDE = 1 << 3
# Nominal times of the watchdog timer in ms by its prescaler WDP3..0 (at 5 V,
# as the datasheet names them).
WDP_BY_MS = {16: 0, 32: 1, 64: 2, 125: 3, 250: 4, 500: 5, 1000: 6, 2000: 7,
             4000: 8, 8000: 9}

# ATtiny85 datasheet, high fuse byte. 0 = programmed.
RSTDISBL = 7
DWEN = 6
SPIEN = 5
WDTON = 4
EESAVE = 3

# Writes of the start of main() that are not the program's own: the frame of
# main() sets the stack pointer and SREG.
FRAME_IO = {0x3D, 0x3E, 0x3F}  # SPL, SPH, SREG


class CheckError(Exception):
    pass


def wdp_bits(wdp):
    return (wdp & 0x07) | (WDP3 if wdp & 0x08 else 0)


def requirement_cell(requirements, req_id):
    """The text of the requirement (second column) of the row req_id."""
    anchor = '<a id="%s"></a>' % req_id.lower()
    rows = [line for line in requirements.splitlines()
            if line.startswith("| " + anchor)]
    if len(rows) != 1:
        raise CheckError("%s: found %d rows in the requirements, expected 1"
                         % (req_id, len(rows)))
    cells = rows[0].split(" | ")
    if len(cells) < 2:
        raise CheckError("%s: row has no requirement column" % req_id)
    return cells[1]


def need(text, phrase, req_id, meaning):
    if phrase not in text:
        raise CheckError(
            '%s no longer says "%s" (%s): update this check together with the row'
            % (req_id, phrase, meaning))


def expected_hfuse(requirements):
    """The high fuse built bit by bit from WD-09."""
    wd09 = requirement_cell(requirements, "WD-09")
    levels = re.findall(r"BODLEVEL ([01]{3})\b", wd09)
    if len(levels) != 1:
        raise CheckError("WD-09: expected one BODLEVEL with 3 bits, found %r"
                         % levels)
    need(wd09, "WDTON programmed", "WD-09", "the watchdog timer always on")
    need(wd09, "RESET must stay the reset pin", "WD-09",
         "RSTDISBL and DWEN not programmed, debugWIRE would take the pin")
    need(wd09, "programmable via ISP", "WD-09", "SPIEN programmed")
    # A bit set here is unprogrammed (1). SPIEN (WD-09: programmable via ISP)
    # and WDTON (WD-09, WD-13: watchdog timer always on) stay 0, programmed.
    fuse = int(levels[0], 2)
    fuse |= 1 << RSTDISBL   # WD-09: RESET stays the reset pin
    fuse |= 1 << DWEN       # WD-09: no debugWIRE on the RESET pin
    fuse |= 1 << EESAVE     # E244: EESAVE stays unset
    return fuse


def expected_wdtcr(requirements):
    """The two writes to WDTCR that WD-13 asks for."""
    wd13 = requirement_cell(requirements, "WD-13")
    times = re.findall(r"approx\. (\d+) ms", wd13)
    if not times:
        raise CheckError("WD-13: no time of the watchdog timer (approx. … ms)")
    ms = int(times[0])
    if ms not in WDP_BY_MS:
        raise CheckError("WD-13: %d ms is no time of the watchdog timer" % ms)
    need(wd13, "always with a reset, never with the interrupt", "WD-13",
         "WDE set, WDIE not set")
    return [WDCE | WDE, WDE | wdp_bits(WDP_BY_MS[ms])]


def parse_disassembly(text):
    """[(function, address, mnemonic, operands)] from avr-objdump -d."""
    function = None
    out = []
    for line in text.splitlines():
        label = re.match(r"^[0-9a-f]+ <([^>]+)>:$", line)
        if label:
            function = label.group(1)
            continue
        parts = line.split("\t")
        if len(parts) < 3 or not re.match(r"^\s*[0-9a-f]+:$", parts[0]):
            continue
        operands = parts[3].strip() if len(parts) > 3 else ""
        out.append((function, int(parts[0].strip()[:-1], 16),
                    parts[2].strip(), operands))
    return out


def io_write(mnemonic, operands):
    """The I/O address an instruction writes, or None."""
    ops = [o.strip() for o in operands.split(",")]
    if mnemonic == "out" and len(ops) == 2:
        return int(ops[0], 0)
    if mnemonic == "sts" and len(ops) == 2:
        addr = int(ops[0], 0)
        if 0x20 <= addr < 0x60:
            return addr - 0x20
    if mnemonic in ("sbi", "cbi"):
        return int(ops[0], 0)
    return None


def register_value(main, index):
    """Value of the register an `out` at main[index] writes: the `ldi` before
    it, with only `ldi` and `out` in between: neither jumps nor changes a
    register."""
    reg = [o.strip() for o in main[index][3].split(",")][1]
    for j in range(index - 1, -1, -1):
        _, _, mnemonic, operands = main[j]
        ops = [o.strip() for o in operands.split(",")]
        if mnemonic == "out":
            continue
        if mnemonic != "ldi":
            break
        if ops[0] == reg:
            return int(ops[1], 0)
    raise CheckError("WD-13: the value written to WDTCR at 0x%x does not come "
                     "from an ldi right before it" % main[index][1])


def check_disassembly(text, wdtcr_values):
    insns = parse_disassembly(text)
    if not any(f == "main" for f, _, _, _ in insns):
        raise CheckError("no main() in the disassembly")
    errors = []

    wdrs = [(f, a) for f, a, m, _ in insns if m == "wdr"]
    if len(wdrs) != 1:
        errors.append("WD-13: %d wdr in the program, expected exactly 1 (%s)"
                      % (len(wdrs), ", ".join("%s at 0x%x" % w for w in wdrs)))
    elif wdrs[0][0] != "main":
        errors.append("WD-13: the wdr is in %s, expected main()" % wdrs[0][0])

    writes = [(f, a, m, o) for f, a, m, o in insns
              if io_write(m, o) == WDTCR_IO]
    if len(writes) != 2:
        errors.append("WD-13: %d writes to WDTCR, expected exactly 2" % len(writes))

    main = [i for i in insns if i[0] == "main"]
    first = [k for k, (_, _, m, o) in enumerate(main)
             if io_write(m, o) is not None and io_write(m, o) not in FRAME_IO][:2]
    if len(first) != 2 or first[1] != first[0] + 1 or any(
            main[k][2] != "out" or io_write(main[k][2], main[k][3]) != WDTCR_IO
            for k in first):
        errors.append("WD-13: the first two writes of main() to an I/O register "
                      "are not two outs to WDTCR right after each other")
    else:
        try:
            values = [register_value(main, k) for k in first]
            if values != wdtcr_values:
                errors.append(
                    "WD-13: main() writes WDTCR %s, expected %s"
                    % (", ".join("0x%02X" % v for v in values),
                       ", ".join("0x%02X" % v for v in wdtcr_values)))
        except CheckError as e:
            errors.append(str(e))
    return errors


def check_hfuse(hfuse, requirements):
    want = expected_hfuse(requirements)
    if int(hfuse, 0) != want:
        return ["WD-09: HFUSE of the Makefile is %s, the row asks for 0x%02X"
                % (hfuse, want)]
    return []


def check(objdump, elf, hfuse, requirements_path):
    with open(requirements_path, encoding="utf-8") as f:
        requirements = f.read()
    errors = check_hfuse(hfuse, requirements)
    if elf is None:
        return errors
    try:
        text = subprocess.run([objdump, "-d", elf], check=True,
                              capture_output=True, text=True).stdout
    except (OSError, subprocess.CalledProcessError) as e:
        raise CheckError("%s -d %s failed: %s" % (objdump, elf, e))
    errors += check_disassembly(text, expected_wdtcr(requirements))
    return errors


# --- Self-test: the check on small disassemblies and rows (make test,
# WD_09_WD_13_check_build_self_test) ---

ROWS = (
    '| <a id="wd-09"></a>WD-09 | The fuses must be set to brown-out detection '
    'at 2.7 V (BODLEVEL 101), the watchdog timer always on (WDTON programmed) '
    'and RESET must stay the reset pin, so that the ATtiny stays programmable '
    'via ISP | E74 | x | HW 2 |\n'
    '| <a id="wd-13"></a>WD-13 | Reset after approx. 250 ms (nominal), always '
    'with a reset, never with the interrupt of the timer instead. | E242 | x | HW 2 |\n')


def disasm(wdtcr=(0x18, 0x0C), wdr_in=("main",), between="", mid="",
           after="", in_vector=""):
    lines = ["00000000 <__vectors>:", "   0:\t0e c0       \trjmp\t.+28"]
    for f in ("__vector_5",):
        lines += ["00000040 <%s>:" % f, "  40:\t1f 92       \tpush\tr1"]
        if f in wdr_in:
            lines.append("  42:\ta8 95       \twdr")
        if in_vector:
            lines.append(in_vector)
    lines += ["000000aa <main>:",
              "  b6:\tf8 94       \tcli",
              "  b8:\tde bf       \tout\t0x3e, r29\t; 62",
              "  bc:\tcd bf       \tout\t0x3d, r28\t; 61",
              "  be:\t88 e1       \tldi\tr24, 0x%02X\t; 1" % wdtcr[0],
              "  c0:\t9c e0       \tldi\tr25, 0x%02X\t; 2" % wdtcr[1]]
    if between:
        lines.append(between)
    lines.append("  c2:\t81 bd       \tout\t0x21, r24\t; 33")
    if mid:
        lines.append(mid)
    lines += ["  c4:\t91 bd       \tout\t0x21, r25\t; 33",
              "  c6:\t18 ba       \tout\t0x18, r1\t; 24"]
    if after:
        lines.append(after)
    lines += ["  d0:\ta8 95       \twdr"] * wdr_in.count("main")
    return "\n".join(lines) + "\n"


def self_test():
    want = expected_wdtcr(ROWS)
    cases = [
        ("clean", disasm(), True),
        ("no wdr", disasm(wdr_in=()), False),
        ("second wdr in main", disasm(wdr_in=("main", "main")), False),
        ("wdr in an interrupt", disasm(wdr_in=("__vector_5",)), False),
        ("8 s", disasm(wdtcr=(0x18, WDE | wdp_bits(9))), False),
        ("WDIE instead of WDE", disasm(wdtcr=(0x18, WDIE | 0x04)), False),
        ("no WDCE first", disasm(wdtcr=(0x08, 0x0C)), False),
        ("value not from ldi", disasm(between="  c1:\t89 2f       \tmov\tr24, r25"), False),
        ("other write first", disasm(between="  c1:\t18 ba       \tout\t0x17, r1\t; 23"), False),
        # 4 cycles between them: past the 4 of the timed sequence.
        ("four ldi between the two writes",
         disasm(mid="\n".join(["  c3:\ta0 e0       \tldi\tr26, 0x00"] * 4)), False),
        ("third write in main",
         disasm(after="  c8:\t81 bd       \tout\t0x21, r24\t; 33"), False),
        ("write in an interrupt",
         disasm(in_vector="  44:\t81 bd       \tout\t0x21, r24\t; 33"), False),
        ("write with sts",
         disasm(after="  c8:\t80 93 41 00 \tsts\t0x0041, r24"), False),
    ]
    failed = 0
    for name, text, ok in cases:
        errors = check_disassembly(text, want)
        if (not errors) != ok:
            failed += 1
            print("FAILED: %s: %s" % (name, errors or "no error"))
    if expected_hfuse(ROWS) != 0xCD:
        failed += 1
        print("FAILED: high fuse from the rows is 0x%02X" % expected_hfuse(ROWS))
    if expected_hfuse(ROWS.replace("BODLEVEL 101", "BODLEVEL 110")) != 0xCE:
        failed += 1
        print("FAILED: BODLEVEL is not taken from the row")
    if check_hfuse("0xCD", ROWS) or not check_hfuse("0xDD", ROWS):
        failed += 1
        print("FAILED: HFUSE is not compared with the row")
    if expected_wdtcr(ROWS.replace("approx. 250 ms", "approx. 500 ms"))[1] != 0x0D:
        failed += 1
        print("FAILED: the time of WD-13 is not taken from the row")
    for bad in ("no BODLEVEL", "BODLEVEL 101 or BODLEVEL 110"):
        try:
            expected_hfuse(ROWS.replace("BODLEVEL 101", bad))
        except CheckError:
            continue
        failed += 1
        print('FAILED: a row with "%s" passes' % bad)
    for phrase in ("WDTON programmed", "RESET must stay the reset pin",
                   "programmable via ISP", "approx. 250 ms",
                   "never with the interrupt"):
        try:
            expected_hfuse(ROWS.replace(phrase, "x"))
            expected_wdtcr(ROWS.replace(phrase, "x"))
        except CheckError:
            continue
        failed += 1
        print('FAILED: a row without "%s" passes' % phrase)
    print("check_build.py self-test: %d of %d failed" % (failed, len(cases) + 11))
    return 1 if failed else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--objdump")
    parser.add_argument("--elf")
    parser.add_argument("--hfuse")
    parser.add_argument("--requirements")
    parser.add_argument("--hfuse-only", action="store_true",
                        help="only HFUSE against WD-09 (before make fuses)")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    if not (args.hfuse and args.requirements):
        parser.error("--hfuse and --requirements are needed")
    if not args.hfuse_only and not (args.objdump and args.elf):
        parser.error("--objdump and --elf are needed without --hfuse-only")
    try:
        errors = check(args.objdump, None if args.hfuse_only else args.elf,
                       args.hfuse, args.requirements)
    except CheckError as e:
        errors = [str(e)]
    if errors:
        for e in errors:
            print("check_build.py: " + e, file=sys.stderr)
        if args.hfuse_only:
            print("check_build.py: HFUSE does not match WD-09, no fuses written",
                  file=sys.stderr)
        else:
            print("check_build.py: %s does not match WD-09/WD-13, no hex written"
                  % args.elf, file=sys.stderr)
        return 1
    if args.hfuse_only:
        print("check_build.py: HFUSE %s as WD-09" % args.hfuse)
    else:
        print("check_build.py: one wdr in main(), WDTCR set first, HFUSE %s as WD-09"
              % args.hfuse)
    return 0


if __name__ == "__main__":
    sys.exit(main())
