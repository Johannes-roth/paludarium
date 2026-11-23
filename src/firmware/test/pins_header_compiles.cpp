// Issue #237: the generated pins.h must compile with the flags of the
// firmware. The pins themselves are checked against the netlist by
// gen_pins.py --check (test pins_header_current).

#include "pins.h"

int main() {
  // One ESP32 pin and one MCP23017 bit, so that the namespaces are used.
  return (pins::kMatrixOe >= 0 && pins::mcp::kCo2Valve >= 0) ? 0 : 1;
}
