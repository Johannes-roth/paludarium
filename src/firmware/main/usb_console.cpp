#include "usb_console.h"

#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"

namespace usb_console {

bool install_driver() {
  static bool tried = false;
  static bool ok = false;
  if (tried) return ok;
  tried = true;
  usb_serial_jtag_driver_config_t config = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
  ok = usb_serial_jtag_driver_install(&config) == ESP_OK;
  if (ok) usb_serial_jtag_vfs_use_driver();
  return ok;
}

}  // namespace usb_console
