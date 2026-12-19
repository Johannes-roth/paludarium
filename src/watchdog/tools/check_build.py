#!/usr/bin/env python3
"""Check of the built watchdog against WD-09 to WD-11 and WD-13 (#378, #383).

The Makefile runs it after building build/watchdog.elf; without it there is no
build/watchdog.hex. It reads the disassembly of avr-objdump and the rows of the
requirements, not the constants of the code, so a change to the code or to the
Makefile that breaks the watchdog timer or a fuse stops the build:

- WD-13: exactly one `wdr` in the program, and it is in main() (never in an
  interrupt).
- WD-13: exactly two writes to WDTCR (I/O 0x21), right after each other, and
  they are the first writes of main() to an I/O register apart from the stack
  pointer and SREG of its start: first WDCE | WDE (the timed sequence of the
  datasheet), then WDE with the time of WD-13 and without WDIE.
- WD-13 "as its first step" (#385): before these two writes main() runs only
  the frame the compiler puts at its start (push, in, sbiw/subi/sbci on the
  frame pointer, cli, rcall .+0, ldi, out to SPL/SPH, and out to SREG of the
  value read from it). Every call, jump, branch, sei or other write there
  fails the check.
- WD-13 "as its first step", WD-10 (#405): from the reset vector to the call
  of main() only the start code of avr-libc runs, instruction by instruction:
  r1 and SREG to 0, the stack pointer, __do_copy_data, __do_clear_bss. A
  constructor (__do_global_ctors) and any code in .init0 to .init8 fail the
  check, also without a function name of its own.
- WD-09: HFUSE of the Makefile equals the high fuse built bit by bit from the
  row of WD-09 (and EESAVE from E244).
- WD-09, WD-10: LFUSE equals the low fuse built from the rows: internal
  oscillator at 8 MHz with CKDIV8 off (WD-09), no clock output on PB4, the
  reset of the ESP32 (WD-10). SUT is in no row: the datasheet default.
- WD-11: EFUSE equals the extended fuse without self-programming.

Writes through a pointer (st) are not seen; main.c writes WDTCR with out.

A review of the code and the breadboard still prove WD-13 (its row), this
check only notices when the code or the fuse value breaks later.

  check_build.py --objdump avr-objdump --elf build/watchdog.elf \
                 --lfuse 0xE2 --hfuse 0xCD --efuse 0xFF \
                 --requirements .../watchdog.md
  check_build.py --fuses-only --lfuse 0xE2 --hfuse 0xCD --efuse 0xFF \
                 --requirements .../watchdog.md   (before the fuses are written)
  check_build.py --self-test
"""

import argparse
import os
import re
import subprocess
import sys
import tempfile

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

# ATtiny85 datasheet, low fuse byte. 0 = programmed.
CKDIV8 = 7
CKOUT = 6
SUT_SHIFT = 4
CKSEL_INTERNAL_8MHZ = 0b0010
SUT_DEFAULT = 0b10  # datasheet default: start-up 14 CK + 64 ms

# ATtiny85 datasheet, extended fuse byte: only bit 0 is used, the others
# read 1.
SELFPRGEN = 0

# Writes of the start of main() that are not the program's own: the frame of
# main() sets the stack pointer and SREG.
FRAME_IO = {0x3D, 0x3E, 0x3F}  # SPL, SPH, SREG
SREG_IO = 0x3F
# The registers of the frame pointer of main().
FRAME_POINTER = {"r28", "r29"}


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


def expected_lfuse(requirements):
    """The low fuse built from WD-09 and WD-10."""
    wd09 = requirement_cell(requirements, "WD-09")
    wd10 = requirement_cell(requirements, "WD-10")
    need(wd09, "internal oscillator at 8 MHz", "WD-09",
         "CKSEL internal 8 MHz, CKDIV8 not programmed")
    need(wd10, "PB4 reset of the ESP32", "WD-10",
         "CKOUT not programmed, it would put the clock on PB4")
    # A bit set here is unprogrammed (1).
    fuse = CKSEL_INTERNAL_8MHZ      # WD-09: internal oscillator at 8 MHz
    fuse |= 1 << CKDIV8             # WD-09: at 8 MHz, not divided to 1 MHz
    fuse |= 1 << CKOUT              # WD-10: PB4 is the reset of the ESP32
    fuse |= SUT_DEFAULT << SUT_SHIFT  # in no row: the datasheet default
    return fuse


def expected_efuse(requirements):
    """The extended fuse built from WD-11."""
    wd11 = requirement_cell(requirements, "WD-11")
    need(wd11, "no bootloader", "WD-11", "SELFPRGEN not programmed")
    return 0xFE | 1 << SELFPRGEN  # WD-11: no self-programming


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
    """[(function, address, mnemonic, operands)] from avr-objdump -dz."""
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


def written_registers(mnemonic, operands):
    """The registers an instruction of the frame writes. sbiw writes the
    pair: r28 and r29, with the carry into r29."""
    reg = [o.strip() for o in operands.split(",")][0]
    if mnemonic == "sbiw":
        return {reg, "r%d" % (int(reg[1:]) + 1)}
    if mnemonic in ("in", "ldi", "subi", "sbci"):
        return {reg}
    return set()


def frame_instruction_ok(main, j):
    """Whether main[j], before the watchdog timer is set, is part of the
    frame the compiler puts at the start of main() (#385): nothing that jumps,
    calls, enables interrupts or writes elsewhere."""
    _, _, mnemonic, operands = main[j]
    ops = [o.strip() for o in operands.split(",")]
    if mnemonic in ("push", "in", "ldi", "cli"):
        return True
    if mnemonic in ("sbiw", "subi", "sbci"):
        return ops[0] in FRAME_POINTER
    if mnemonic == "rcall":
        return ops[0].split()[0] == ".+0"  # room on the stack, no call
    if mnemonic == "out":
        io = io_write(mnemonic, operands)
        if io in (0x3D, 0x3E):
            return True
        if io == SREG_IO:
            # Only the value read from SREG before: the frame puts back the
            # interrupt flag as it was (off after a reset). A register main()
            # has not written still holds what it held before a reset.
            for k in range(j - 1, -1, -1):
                if ops[1] in written_registers(main[k][2], main[k][3]):
                    return (main[k][2] == "in"
                            and int(main[k][3].split(",")[1], 0) == SREG_IO)
            return False
    return False


def check_before_setup(main, first):
    """WD-13 "as its first step": errors for what main() runs before its
    first write to WDTCR, apart from its frame."""
    return ["WD-13: main() runs \"%s\" at 0x%x before it sets the watchdog "
            "timer" % (("%s %s" % main[j][2:4]).strip(), main[j][1])
            for j in range(first) if not frame_instruction_ok(main, j)]


# The start code of avr-libc and libgcc, block by block: (mnemonic, operands),
# with K for a constant the linker fills in. The jumps stay within their block.
START_INIT = [("eor", "r1,r1"), ("out", "0x3f,r1"), ("ldi", "r28,K"),
              ("ldi", "r29,K"), ("out", "0x3e,r29"), ("out", "0x3d,r28")]
START_BLOCKS = [
    # __do_copy_data: the initialized variables.
    [("ldi", "r17,K"), ("ldi", "r26,K"), ("ldi", "r27,K"), ("ldi", "r30,K"),
     ("ldi", "r31,K"), ("rjmp", ".+4"), ("lpm", "r0,Z+"), ("st", "X+,r0"),
     ("cpi", "r26,K"), ("cpc", "r27,r17"), ("brne", ".-10")],
    # __do_clear_bss: the variables that start at 0.
    [("ldi", "r18,K"), ("ldi", "r26,K"), ("ldi", "r27,K"), ("rjmp", ".+2"),
     ("st", "X+,r1"), ("cpi", "r26,K"), ("cpc", "r27,r18"), ("brne", ".-8")],
]


def count_matching(insns, at, block):
    """How many instructions from insns[at] on are those of block."""
    for n, (mnemonic, operands) in enumerate(block):
        if at + n >= len(insns):
            return n
        want = re.escape(operands).replace("K", "0x[0-9A-Fa-f]{2}")
        if (insns[at + n][2] != mnemonic
                or not re.fullmatch(want, insns[at + n][3].replace(" ", ""))):
            return n
    return len(block)


def jump_target(insn):
    """The address a jump or call leads to, or None."""
    _, address, mnemonic, operands = insn
    if mnemonic in ("rjmp", "rcall"):
        offset = re.fullmatch(r"\.([+-]\d+)", operands)
        return address + 2 + int(offset.group(1)) if offset else None
    if mnemonic in ("jmp", "call") and re.fullmatch(r"0x[0-9a-f]+", operands):
        return int(operands, 16)
    return None


def check_start_code(insns):
    """WD-13, WD-10: errors for code that runs before main() and is not the
    start code of avr-libc (#405)."""
    index = {a: i for i, (_, a, _, _) in enumerate(insns)}
    main_at = next(a for f, a, _, _ in insns if f == "main")
    at = None
    if insns[0][1] == 0 and insns[0][2] in ("rjmp", "jmp"):
        at = index.get(jump_target(insns[0]))
    if at is None:
        return ["WD-13: the reset vector does not jump to the start code"]
    matched = count_matching(insns, at, START_INIT)
    at += matched
    if matched == len(START_INIT):
        for block in START_BLOCKS:
            matched = count_matching(insns, at, block)
            if matched == len(block):
                at += matched
        if (at < len(insns) and insns[at][2] in ("rcall", "call")
                and jump_target(insns[at]) == main_at):
            return []
    if at >= len(insns):
        return ["WD-13: the start code does not call main()"]
    function, address, mnemonic, operands = insns[at]
    return ["WD-13, WD-10: \"%s\" at 0x%x in %s runs before main() and is not "
            "the start code of avr-libc (a constructor, code in .init0 to "
            ".init8, or another version of avr-gcc: compare the block from "
            "there with START_INIT and START_BLOCKS)" % (("%s %s" % (mnemonic, operands)).strip(), address,
                          function)]


def check_disassembly(text, wdtcr_values):
    insns = parse_disassembly(text)
    if not any(f == "main" for f, _, _, _ in insns):
        raise CheckError("no main() in the disassembly")
    errors = check_start_code(insns)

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
        errors += check_before_setup(main, first[0])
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


def fuse_value(name, value):
    """A fuse value as the Makefile writes it: 0x and two hex digits."""
    if not re.fullmatch(r"0x[0-9A-Fa-f]{2}", value):
        raise CheckError("%s is %r, expected 0x and two hex digits" % (name, value))
    return int(value, 16)


def check_fuses(lfuse, hfuse, efuse, requirements):
    errors = []
    for name, value, want, rows in (
            ("LFUSE", lfuse, expected_lfuse(requirements), "WD-09, WD-10"),
            ("HFUSE", hfuse, expected_hfuse(requirements), "WD-09"),
            ("EFUSE", efuse, expected_efuse(requirements), "WD-11")):
        if fuse_value(name, value) != want:
            errors.append("%s: %s of the Makefile is %s, the rows ask for 0x%02X"
                          % (rows, name, value, want))
    return errors


def check(objdump, elf, lfuse, hfuse, efuse, requirements_path):
    with open(requirements_path, encoding="utf-8") as f:
        requirements = f.read()
    errors = check_fuses(lfuse, hfuse, efuse, requirements)
    if elf is None:
        return errors
    try:
        # -z: without it objdump leaves out longer runs of nop.
        text = subprocess.run([objdump, "-dz", elf], check=True,
                              capture_output=True, text=True).stdout
    except (OSError, subprocess.CalledProcessError) as e:
        raise CheckError("%s -dz %s failed: %s" % (objdump, elf, e))
    errors += check_disassembly(text, expected_wdtcr(requirements))
    return errors


# --- Self-test: the check on small disassemblies and rows (make test,
# WD_09_to_13_check_build_self_test) ---

FUSES = ("0xE2", "0xCD", "0xFF")

ROWS = (
    '| <a id="wd-09"></a>WD-09 | The fuses must be set to brown-out detection '
    'at 2.7 V (BODLEVEL 101), the watchdog timer always on (WDTON programmed) '
    'and RESET must stay the reset pin, so that the ATtiny stays programmable '
    'via ISP, and the internal oscillator at 8 MHz | E74 | x | HW 2 |\n'
    '| <a id="wd-10"></a>WD-10 | Pins: PB3 enable (output), PB4 reset of the '
    'ESP32 (output) | E88 | x | HW 2 |\n'
    '| <a id="wd-11"></a>WD-11 | No way to be changed from the ESP32: no '
    'bootloader, programmed only via ISP | E44 | x | HW 2 |\n'
    '| <a id="wd-13"></a>WD-13 | Reset after approx. 250 ms (nominal), always '
    'with a reset, never with the interrupt of the timer instead. | E242 | x | HW 2 |\n')


# The start code as avr-gcc 7.3.0 builds it for the watchdog, a function per
# line that ends with ":".
INIT_CODE = ["__ctors_end:", "eor r1, r1", "out 0x3f, r1", "ldi r28, 0x5F",
             "ldi r29, 0x02", "out 0x3e, r29", "out 0x3d, r28"]
COPY_DATA = ["__do_copy_data:", "ldi r17, 0x00", "ldi r26, 0x60",
             "ldi r27, 0x00", "ldi r30, 0x4E", "ldi r31, 0x05", "rjmp .+4",
             "lpm r0, Z+", "st X+, r0", "cpi r26, 0x64", "cpc r27, r17",
             "brne .-10"]
CLEAR_BSS = ["__do_clear_bss:", "ldi r18, 0x00", "ldi r26, 0x60",
             "ldi r27, 0x00", "rjmp .+2", ".do_clear_bss_loop:", "st X+, r1",
             ".do_clear_bss_start:", "cpi r26, 0x63", "cpc r27, r18",
             "brne .-8"]
# With a constructor: the loop that calls all of them.
GLOBAL_CTORS = ["__do_global_ctors:", "ldi r17, 0x00", "ldi r28, 0x10",
                "ldi r29, 0x00", "rjmp .+6", "sbiw r28, 0x01", "movw r30, r28",
                "rcall .+1236", "cpi r28, 0x0F", "cpc r29, r17", "brne .-12"]
# A function in .init3 that sets the enable High.
ENABLE_HIGH = ["sbi 0x17, 3", "sbi 0x18, 3"]


def start_code(code, at=0x1e):
    """The lines of avr-objdump for the start code and the call of main()."""
    lines = []
    for item in code + ["call"]:
        if item.endswith(":"):
            lines.append("%08x <%s>:" % (at, item[:-1]))
            continue
        if item == "call":
            item = "rcall .+%d" % (MAIN_AT - at - 2)
        mnemonic, operands = item.split(" ", 1)
        lines.append("  %x:\t00 00       \t%s\t%s" % (at, mnemonic, operands))
        at += 2
    return lines


MAIN_AT = 0xaa


def disasm(wdtcr=(0x18, 0x0C), wdr_in=("main",), between="", mid="",
           after="", in_vector="", before="", init=INIT_CODE,
           start=CLEAR_BSS, reset="rjmp\t.+28     "):
    lines = ["00000000 <__vectors>:",
             "   0:\t0e c0       \t%s\t; 0x1e <__ctors_end>" % reset]
    lines += start_code(init + start)
    for f in ("__vector_5",):
        lines += ["00000040 <%s>:" % f, "  40:\t1f 92       \tpush\tr1"]
        if f in wdr_in:
            lines.append("  42:\ta8 95       \twdr")
        if in_vector:
            lines.append(in_vector)
    # The start of main() as avr-gcc builds it: its frame.
    lines += ["000000aa <main>:",
              "  aa:\tcf 93       \tpush\tr28",
              "  ac:\tdf 93       \tpush\tr29",
              "  ae:\tcd b7       \tin\tr28, 0x3d\t; 61",
              "  b0:\tde b7       \tin\tr29, 0x3e\t; 62",
              "  b2:\te1 97       \tsbiw\tr28, 0x31\t; 49",
              "  b4:\t0f b6       \tin\tr0, 0x3f\t; 63",
              "  b6:\tf8 94       \tcli",
              "  b8:\tde bf       \tout\t0x3e, r29\t; 62",
              "  ba:\t0f be       \tout\t0x3f, r0\t; 63",
              "  bc:\tcd bf       \tout\t0x3d, r28\t; 61"]
    if before:
        lines.append(before)
    lines += ["  be:\t88 e1       \tldi\tr24, 0x%02X\t; 1" % wdtcr[0],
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


SCRIPT = os.path.abspath(__file__)
MAKEFILE = os.path.join(os.path.dirname(SCRIPT), "..", "Makefile")


def run_script(tmp, fuses, text=None):
    """Exit code of this script as the Makefile calls it, on the rows of the
    self-test: with --fuses-only, or with a stand-in for avr-objdump that
    prints text."""
    rows = os.path.join(tmp, "rows.md")
    with open(rows, "w", encoding="utf-8") as f:
        f.write(ROWS)
    args = [sys.executable, SCRIPT, "--lfuse", fuses[0], "--hfuse", fuses[1],
            "--efuse", fuses[2], "--requirements", rows]
    if text is None:
        args.append("--fuses-only")
    else:
        listing = os.path.join(tmp, "disasm.txt")
        with open(listing, "w", encoding="utf-8") as f:
            f.write(text)
        objdump = os.path.join(tmp, "objdump")
        with open(objdump, "w", encoding="utf-8") as f:
            f.write("#!/bin/sh\n[ \"$1\" = -dz ] && cat '%s'\n" % listing)
        os.chmod(objdump, 0o755)
        args += ["--objdump", objdump, "--elf", "unused.elf"]
    return subprocess.run(args, capture_output=True).returncode


def prerequisites(makefile, target):
    """The prerequisites of target in the Makefile, as written there."""
    for line in makefile.splitlines():
        if line.startswith(target + ":"):
            return line[len(target) + 1:].split()
    return None


def recipe(makefile, target):
    """The lines of the recipe of target, as written there."""
    lines = makefile.splitlines()
    for i, line in enumerate(lines):
        if line.startswith(target + ":"):
            out = []
            for rest in lines[i + 1:]:
                if not rest.startswith("\t"):
                    break
                out.append(rest)
            return out
    return None


# The recipes that check and write the fuses, line by line: no "-" that
# ignores an error, no "|| true", no fixed value instead of the variables.
RECIPES = {
    "$(BUILD)/watchdog.checked": [
        "\trm -f $(BUILD)/watchdog.hex $@",
        "\tpython3 $(CHECK_BUILD) --objdump $(OBJDUMP) --elf $< $(FUSE_ARGS) "
        "--requirements $(REQUIREMENTS)",
        "\ttouch $@"],
    "check-fuses": [
        "\tpython3 $(CHECK_BUILD) --fuses-only $(FUSE_ARGS) "
        "--requirements $(REQUIREMENTS)"],
}
FUSES_WRITE = ("\t$(AVRDUDE) -U lfuse:w:$(LFUSE):m -U hfuse:w:$(HFUSE):m "
               "-U efuse:w:$(EFUSE):m")
FUSES_VERIFY = "-U lfuse:v:$(LFUSE):m -U hfuse:v:$(HFUSE):m -U efuse:v:$(EFUSE):m"


def self_test_wiring():
    """The script as a whole and its place in the Makefile: the exit code that
    stops make, and the targets that wait for it."""
    failed = []
    with tempfile.TemporaryDirectory() as tmp:
        for name, fuses, text, ok in (
                ("fuses only, clean", FUSES, None, True),
                ("fuses only, LFUSE 0x62", ("0x62", "0xCD", "0xFF"), None, False),
                ("fuses only, EFUSE 0xFE", ("0xE2", "0xCD", "0xFE"), None, False),
                ("fuses only, LFUSE E2 without 0x", ("E2", "0xCD", "0xFF"), None, False),
                ("fuses only, LFUSE 0xE_2", ("0xE_2", "0xCD", "0xFF"), None, False),
                ("program, clean", FUSES, disasm(), True),
                ("program, LFUSE 0x62", ("0x62", "0xCD", "0xFF"), disasm(), False),
                ("program, no wdr", FUSES, disasm(wdr_in=()), False)):
            if (run_script(tmp, fuses, text) == 0) != ok:
                failed.append("exit code of the script: " + name)
    with open(MAKEFILE, encoding="utf-8") as f:
        makefile = f.read()
    for target, needed in (
            ("$(BUILD)/watchdog.hex", "$(BUILD)/watchdog.checked"),
            ("fuses", "check-fuses"),
            ("flash", "check-fuses"),
            ("flash", "$(BUILD)/watchdog.hex"),
            ("flash-hang-test", "check-fuses")):
        if needed not in (prerequisites(makefile, target) or []):
            failed.append("Makefile: %s does not wait for %s" % (target, needed))
    for target, lines in RECIPES.items():
        if recipe(makefile, target) != lines:
            failed.append("Makefile: the recipe of %s is not the check as "
                          "written in RECIPES" % target)
    fuses = recipe(makefile, "fuses") or []
    if not fuses or fuses[0] != FUSES_WRITE or FUSES_VERIFY not in fuses[1]:
        failed.append("Makefile: fuses does not write and read back "
                      "$(LFUSE), $(HFUSE), $(EFUSE)")
    if "VERIFY_FUSES = $(AVRDUDE) " + FUSES_VERIFY not in makefile:
        failed.append("Makefile: VERIFY_FUSES does not compare "
                      "$(LFUSE), $(HFUSE), $(EFUSE)")
    if re.search(r"^\.IGNORE|MAKEFLAGS", makefile, re.M):
        failed.append("Makefile: .IGNORE or MAKEFLAGS set")
    if "FUSE_ARGS = --lfuse $(LFUSE) --hfuse $(HFUSE) --efuse $(EFUSE)" not in makefile:
        failed.append("Makefile: FUSE_ARGS does not pass the three fuses")
    return failed, 8 + 5 + 2 + 3 + 1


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
        # #385: before the watchdog timer is set only the frame.
        ("room on the stack with rcall .+0",
         disasm(before="  bd:\t00 d0       \trcall\t.+0      \t; 0xc0 <main+0x16>"), True),
        ("bigger frame with subi and sbci",
         disasm(before="  bd:\tc0 56       \tsubi\tr28, 0x60\n"
                       "  bd:\td0 40       \tsbci\tr29, 0x00"), True),
        ("call before the setup",
         disasm(before="  bd:\t37 d0       \trcall\t.+110    \t; 0x12c <helper>"), False),
        ("long call before the setup",
         disasm(before="  bd:\t0e 94 96 00 \tcall\t0x12c\t; 0x12c <helper>"), False),
        ("jump before the setup",
         disasm(before="  bd:\t01 c0       \trjmp\t.+2      \t; 0xc0 <main+0x16>"), False),
        ("branch before the setup",
         disasm(before="  bd:\te1 f7       \tbrne\t.-8      \t; 0xb6 <main+0xc>"), False),
        ("sei before the setup", disasm(before="  bd:\t78 94       \tsei"), False),
        ("st before the setup", disasm(before="  bd:\t1d 92       \tst\tX+, r1"), False),
        ("SREG from ldi before the setup",
         disasm(before="  bd:\t80 e8       \tldi\tr24, 0x80\t; 128\n"
                       "  bd:\t8f bf       \tout\t0x3f, r24\t; 63"), False),
        ("SREG from r0 read from another register",
         disasm(before="  bd:\t0e b6       \tin\tr0, 0x3e\t; 62\n"
                       "  bd:\t0f be       \tout\t0x3f, r0\t; 63"), False),
        ("sbiw on another register before the setup",
         disasm(before="  bd:\t11 97       \tsbiw\tr26, 0x01"), False),
        ("SREG from a register main() has not written",
         disasm(before="  bd:\t8f bf       \tout\t0x3f, r24\t; 63"), False),
        # The last instruction that writes the register counts, not the in.
        ("SREG from r24 overwritten by ldi",
         disasm(before="  bd:\t8f b7       \tin\tr24, 0x3f\t; 63\n"
                       "  bd:\t80 e8       \tldi\tr24, 0x80\t; 128\n"
                       "  bd:\t8f bf       \tout\t0x3f, r24\t; 63"), False),
        ("SREG from r28 changed by subi",
         disasm(before="  bd:\tcf b7       \tin\tr28, 0x3f\t; 63\n"
                       "  bd:\tc0 58       \tsubi\tr28, 0x80\t; 128\n"
                       "  bd:\tcf bf       \tout\t0x3f, r28\t; 63"), False),
        ("SREG from r29 changed by sbci",
         disasm(before="  bd:\tdf b7       \tin\tr29, 0x3f\t; 63\n"
                       "  bd:\td0 48       \tsbci\tr29, 0x80\t; 128\n"
                       "  bd:\tdf bf       \tout\t0x3f, r29\t; 63"), False),
        ("SREG from r29 after sbiw on the pair",
         disasm(before="  bd:\tdf b7       \tin\tr29, 0x3f\t; 63\n"
                       "  bd:\t21 97       \tsbiw\tr28, 0x01\n"
                       "  bd:\tdf bf       \tout\t0x3f, r29\t; 63"), False),
    ]
    # #405: from the reset to main() only the start code of avr-libc.
    cases += [
        ("initialized variables", disasm(start=COPY_DATA + CLEAR_BSS), True),
        ("no variables", disasm(start=[]), True),
        ("constructor", disasm(start=CLEAR_BSS + GLOBAL_CTORS), False),
        ("function in .init0",
         disasm(init=["early:"] + ENABLE_HIGH + INIT_CODE), False),
        ("function in .init3",
         disasm(start=["early:"] + ENABLE_HIGH + CLEAR_BSS), False),
        ("function in .init8",
         disasm(start=CLEAR_BSS + ["early:"] + ENABLE_HIGH), False),
        # It then shows up as a part of the function before it.
        ("code in .init3 without a name",
         disasm(start=ENABLE_HIGH + CLEAR_BSS), False),
        ("call in .init8", disasm(start=CLEAR_BSS + ["early:", "rcall .+400"]), False),
        ("changed start code",
         disasm(init=INIT_CODE[:-1] + ["out 0x18, r28"]), False),
        ("start code cut short", disasm(init=INIT_CODE[:-1]), False),
        ("block cut short", disasm(start=CLEAR_BSS[:-1]), False),
        ("nop in .init3", disasm(start=["nop "] * 16 + CLEAR_BSS), False),
        ("reset vector to another function", disasm(reset="rjmp\t.+62     "), False),
        ("no jump at the reset vector", disasm(reset="nop\t        "), False),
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
    if check_fuses(*FUSES, ROWS):
        failed += 1
        print("FAILED: the fuses of the rows do not pass")
    # A wrong value of each fuse: WDTON off, CKDIV8 on, CKOUT on, CKSEL
    # external clock, SUT shorter, self-programming on.
    checks = 6
    for wrong in (("0xE2", "0xDD", "0xFF"), ("0x62", "0xCD", "0xFF"),
                  ("0xA2", "0xCD", "0xFF"), ("0xE0", "0xCD", "0xFF"),
                  ("0xD2", "0xCD", "0xFF"), ("0xE2", "0xCD", "0xFE")):
        checks += 1
        if not check_fuses(*wrong, ROWS):
            failed += 1
            print("FAILED: the fuses %s pass" % (wrong,))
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
    phrases = ("WDTON programmed", "RESET must stay the reset pin",
               "programmable via ISP", "approx. 250 ms",
               "never with the interrupt", "internal oscillator at 8 MHz",
               "PB4 reset of the", "no bootloader")
    for phrase in phrases:
        rows = ROWS.replace(phrase, "x")
        try:
            check_fuses(*FUSES, rows)
            expected_wdtcr(rows)
        except CheckError:
            continue
        failed += 1
        print('FAILED: a row without "%s" passes' % phrase)
    wiring, wiring_checks = self_test_wiring()
    for e in wiring:
        failed += 1
        print("FAILED: " + e)
    total = len(cases) + checks + len(phrases) + wiring_checks
    print("check_build.py self-test: %d of %d failed" % (failed, total))
    return 1 if failed else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--objdump")
    parser.add_argument("--elf")
    parser.add_argument("--lfuse")
    parser.add_argument("--hfuse")
    parser.add_argument("--efuse")
    parser.add_argument("--requirements")
    parser.add_argument("--fuses-only", action="store_true",
                        help="only the fuses (before they are written)")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    if not (args.lfuse and args.hfuse and args.efuse and args.requirements):
        parser.error("--lfuse, --hfuse, --efuse and --requirements are needed")
    if not args.fuses_only and not (args.objdump and args.elf):
        parser.error("--objdump and --elf are needed without --fuses-only")
    try:
        errors = check(args.objdump, None if args.fuses_only else args.elf,
                       args.lfuse, args.hfuse, args.efuse, args.requirements)
    except CheckError as e:
        errors = [str(e)]
    if errors:
        for e in errors:
            print("check_build.py: " + e, file=sys.stderr)
        if args.fuses_only:
            print("check_build.py: the fuses do not match the rows, none written",
                  file=sys.stderr)
        else:
            print("check_build.py: %s does not match WD-09 to WD-13, no hex written"
                  % args.elf, file=sys.stderr)
        return 1
    fuses = "LFUSE %s, HFUSE %s, EFUSE %s as WD-09 to WD-11" % (
        args.lfuse, args.hfuse, args.efuse)
    if args.fuses_only:
        print("check_build.py: " + fuses)
    else:
        print("check_build.py: only the start code before main(), one wdr in "
              "main(), WDTCR set first, " + fuses)
    return 0


if __name__ == "__main__":
    sys.exit(main())
