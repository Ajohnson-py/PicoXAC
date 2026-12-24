#include "usbDevice.h"

#include "tusb.h"

namespace UsbDevice {

namespace { PicoXAC::DeviceConfig config; }

void initialize(const PicoXAC::DeviceConfig& newConfig) {
    config = newConfig;
    tusb_init();
}

void task() {
    tud_task();
}

bool sendReport(const PicoXAC::detail::inputReport& report) {
    if (!tud_hid_n_ready(0)) {
        return false;
    }

    return tud_hid_report(
        0,
        &report,
        sizeof(report)
    );
}

const PicoXAC::DeviceConfig& getConfig() {
    return config;
}

} // namespace UsbDevice
