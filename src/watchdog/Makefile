# Program of the watchdog, ATtiny85, plain C with avr-gcc (E222).
#
#   make            build build/watchdog.hex (warnings are errors)
#   make test       unit tests of the logic on the computer (E225) and the
#                   check that pins.h is current (#256)
#   make size       how much flash and RAM the program uses
#   make fuses PORT=/dev/cu.usbmodemXXXX   write the fuses (WD-09) and read
#                                          them back, first on a new ATtiny
#   make flash PORT=/dev/cu.usbmodemXXXX   write the program (Arduino as ISP,
#                                          E85), only if the fuses match
#
# Flashing and fuses only with the ATtiny in the programmer, never in the
# circuit (WD-11).

MCU := attiny85
# WD-09: internal oscillator at 8 MHz.
F_CPU := 8000000UL

# WD-09: low 0xE2 = internal 8 MHz, CKDIV8 off. high 0xDD = BODLEVEL 101
# (2.7 V), RESET stays the reset pin, ISP (SPIEN) on, EEPROM not kept on a
# chip erase. extended 0xFF = no self-programming, no bootloader (WD-11).
LFUSE := 0xE2
HFUSE := 0xDD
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

.PHONY: all size test flash fuses clean check-port

all: $(BUILD)/watchdog.hex

# The Makefile is a prerequisite: a change to F_CPU or the flags rebuilds.
$(BUILD)/watchdog.elf: $(SOURCES) logic/wd_logic.h pins.h $(GEN_PINS) $(NETLIST) Makefile | $(BUILD)
	python3 $(GEN_PINS) --check
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@

$(BUILD)/watchdog.hex: $(BUILD)/watchdog.elf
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

# WD-09: the program is written only to an ATtiny whose fuses match. A new
# ATtiny runs at 1 MHz (CKDIV8 on) and without brown-out detection: with the
# program built for 8 MHz every time of the watchdog would be 8 times longer.
flash: $(BUILD)/watchdog.hex check-port
	$(AVRDUDE) -U lfuse:v:$(LFUSE):m -U hfuse:v:$(HFUSE):m -U efuse:v:$(EFUSE):m \
	  || (echo "Not flashed: the fuses do not match WD-09 or the ATtiny does not answer. On a new ATtiny first: make fuses PORT=$(PORT)" && false)
	$(AVRDUDE) -U flash:w:$<:i

# WD-09: write the fuses, then read them back in a second run and compare.
fuses: check-port
	$(AVRDUDE) -U lfuse:w:$(LFUSE):m -U hfuse:w:$(HFUSE):m -U efuse:w:$(EFUSE):m
	$(AVRDUDE) -U lfuse:v:$(LFUSE):m -U hfuse:v:$(HFUSE):m -U efuse:v:$(EFUSE):m \
	  || (echo "The fuses read back do not match WD-09." && false)
	@echo "Fuses read back and match WD-09: lfuse $(LFUSE), hfuse $(HFUSE), efuse $(EFUSE)."

clean:
	rm -rf $(BUILD)
