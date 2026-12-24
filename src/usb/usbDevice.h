#include "PicoXAC/deviceConfig.h"
#include "PicoXAC/detail/inputReport.h"

namespace UsbDevice {

void initialize(const PicoXAC::DeviceConfig& newConfig);
void task();
bool sendReport(const PicoXAC::detail::inputReport& report);
const PicoXAC::DeviceConfig& getConfig();

} // namespace UsbDevice
