# Program of the watchdog, ATtiny85, plain C with avr-gcc (E222).
#
#   make            build build/watchdog.hex (warnings are errors), only if
#                   the check of the built program and the fuses against
#                   WD-09 to WD-13 passes
#   make test       unit tests of the logic on the computer (E225), the
#                   check that pins.h is current (#256) and the self-test of
#                   the check of the program and the fuses (#378, #383)
#   make size       how much flash and RAM the program uses
#   make fuses PORT=/dev/cu.usbmodemXXXX   write the fuses (WD-09) and read
#                                          them back, first on a new ATtiny
#   make flash PORT=/dev/cu.usbmodemXXXX   write the program (Arduino as ISP,
#                                          E85), only if the fuses match
#   make hang-test                         build the two test builds of WD-13
#                                          that hang on purpose (README)
#   make flash-hang-test HANG=loop PORT=/dev/cu.usbmodemXXXX
#                                          write one of them (HANG=loop or
#                                          sleep), only if the fuses match
#
# Flashing and fuses only with the ATtiny in the programmer, never in the
# circuit (WD-11).

MCU := attiny85
# WD-09: internal oscillator at 8 MHz.
F_CPU := 8000000UL

# WD-09: low 0xE2 = internal 8 MHz, CKDIV8 off, no clock output on PB4 (CKOUT
# not programmed, PB4 is the reset of the ESP32, WD-10), start-up time SUT 10
# (the datasheet default, in no row). high 0xCD = BODLEVEL 101
# (2.7 V), watchdog timer always on (WDTON programmed, WD-13, E242), EEPROM
# not kept on a chip erase (EESAVE not programmed, E244), ISP (SPIEN) on,
# debugWIRE off, RESET stays the reset pin. extended 0xFF = no
# self-programming, no bootloader (WD-11).
LFUSE := 0xE2
HFUSE := 0xCD
EFUSE := 0xFF

# Arduino Leonardo as ISP (E239), sketch ArduinoISP at 19200 baud. Type
# arduino, not stk500v1 as on the Uno: the USB port of the ATmega32U4 sends
# only once DTR is set, and the type arduino sets it (as the Arduino IDE
# does for "Arduino as ISP (ATmega32U4)").
PROGRAMMER := arduino
BAUD := 19200

AVRDUDE = avrdude -p $(MCU) -c $(PROGRAMMER) -P $(PORT) -b $(BAUD)

CC := avr-gcc
OBJCOPY := avr-objcopy
OBJDUMP := avr-objdump
SIZE := avr-size
CFLAGS := -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=c11 -Wall -Wextra -Werror \
          -ffunction-sections -fdata-sections -I.
LDFLAGS := -mmcu=$(MCU) -Wl,--gc-sections

SOURCES := main.c logic/wd_logic.c
BUILD := build
# pins.h is generated from the netlist (#256), the build stops when it is not
# current: run src/firmware/tools/gen_pins.py. Its --check covers the pin
# header of the firmware too, so a stale one of either stops this build.
GEN_PINS := ../firmware/tools/gen_pins.py
NETLIST := ../../hardware_design/assembly_plan/connections.json

.PHONY: all size test flash fuses hang-test flash-hang-test clean check-port check-hang check-fuses

# The test builds of WD-13 are built every time too, so that the CI builds
# them with the same flags.
all: $(BUILD)/watchdog.hex hang-test

# The Makefile is a prerequisite: a change to F_CPU or the flags rebuilds.
$(BUILD)/watchdog.elf: $(SOURCES) logic/wd_logic.h pins.h $(GEN_PINS) $(NETLIST) Makefile | $(BUILD)
	python3 $(GEN_PINS) --check
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@

# Issues #378, #383: the built program and the fuses against the rows of
# WD-09 to WD-13, not against the constants here: one wdr, in main(), WDTCR set
# first to the time of WD-13 with a reset, LFUSE, HFUSE and EFUSE as the rows
# ask. Without the stamp there is no
# hex, so make flash never writes a program that fails it, and the hex of an
# earlier build is deleted first, so none is left lying around either.
CHECK_BUILD := tools/check_build.py
FUSE_ARGS = --lfuse $(LFUSE) --hfuse $(HFUSE) --efuse $(EFUSE)
REQUIREMENTS := ../../software_design/requirements/watchdog.md
$(BUILD)/watchdog.checked: $(BUILD)/watchdog.elf $(CHECK_BUILD) $(REQUIREMENTS) Makefile
	rm -f $(BUILD)/watchdog.hex $@
	python3 $(CHECK_BUILD) --objdump $(OBJDUMP) --elf $< $(FUSE_ARGS) --requirements $(REQUIREMENTS)
	touch $@

$(BUILD)/watchdog.hex: $(BUILD)/watchdog.elf $(BUILD)/watchdog.checked
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# WD-13: test builds for the breadboard that hang on purpose (README), each in
# a file of its own, so that make flash never writes one of them.
HANG_loop := 1
HANG_sleep := 2
hang-test: $(BUILD)/watchdog_hang_loop.hex $(BUILD)/watchdog_hang_sleep.hex
.SECONDARY: $(BUILD)/watchdog_hang_loop.elf $(BUILD)/watchdog_hang_sleep.elf

$(BUILD)/watchdog_hang_%.elf: $(SOURCES) logic/wd_logic.h pins.h $(GEN_PINS) $(NETLIST) Makefile | $(BUILD)
	python3 $(GEN_PINS) --check
	$(CC) $(CFLAGS) -DWD_TEST_HANG=$(HANG_$*) $(SOURCES) $(LDFLAGS) -o $@

$(BUILD)/watchdog_hang_%.hex: $(BUILD)/watchdog_hang_%.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

$(BUILD):
	mkdir -p $@

size: $(BUILD)/watchdog.elf
	$(SIZE) --format=avr --mcu=$(MCU) $<

test:
	cmake -S test -B $(BUILD)/test
	cmake --build $(BUILD)/test
	ctest --test-dir $(BUILD)/test --output-on-failure

check-port:
	@test -n "$(PORT)" || (echo "PORT is missing, e.g. make flash PORT=/dev/cu.usbmodem1101" && false)

check-fuses:
	python3 $(CHECK_BUILD) --fuses-only $(FUSE_ARGS) --requirements $(REQUIREMENTS)

check-hang:
	@test "$(HANG)" = loop -o "$(HANG)" = sleep || (echo "HANG is loop or sleep, e.g. make flash-hang-test HANG=loop PORT=/dev/cu.usbmodem1101" && false)

# WD-09: the program is written only to an ATtiny whose fuses match, and only
# with fuse values that match the rows (check-fuses, also when they are given
# on the command line). A new
# ATtiny runs at 1 MHz (CKDIV8 on) and without brown-out detection: with the
# program built for 8 MHz every time of the watchdog would be 8 times longer.
# An ATtiny with the fuses of before WD-13 (high 0xDD) does not match either.
VERIFY_FUSES = $(AVRDUDE) -U lfuse:v:$(LFUSE):m -U hfuse:v:$(HFUSE):m -U efuse:v:$(EFUSE):m \
	  || (echo "Not flashed: the fuses do not match WD-09 or the ATtiny does not answer. On a new ATtiny first: make fuses PORT=$(PORT)" && false)

flash: $(BUILD)/watchdog.hex check-port check-fuses
	$(VERIFY_FUSES)
	$(AVRDUDE) -U flash:w:$<:i

# WD-13: a test build, for the breadboard only. Afterwards make flash.
flash-hang-test: check-hang check-port check-fuses $(BUILD)/watchdog_hang_$(HANG).hex
	$(VERIFY_FUSES)
	$(AVRDUDE) -U flash:w:$(BUILD)/watchdog_hang_$(HANG).hex:i
	@echo "Test build of WD-13 ($(HANG)) written. Write the program again afterwards: make flash PORT=$(PORT)"

# WD-09: write the fuses, then read them back in a second run and compare.
# First the fuses against the rows of WD-09 to WD-11 (#378, #383), not only
# against themselves.
fuses: check-port check-fuses
	$(AVRDUDE) -U lfuse:w:$(LFUSE):m -U hfuse:w:$(HFUSE):m -U efuse:w:$(EFUSE):m
	$(AVRDUDE) -U lfuse:v:$(LFUSE):m -U hfuse:v:$(HFUSE):m -U efuse:v:$(EFUSE):m \
	  || (echo "The fuses read back do not match WD-09." && false)
	@echo "Fuses read back and match WD-09: lfuse $(LFUSE), hfuse $(HFUSE), efuse $(EFUSE)."

clean:
	rm -rf $(BUILD)
