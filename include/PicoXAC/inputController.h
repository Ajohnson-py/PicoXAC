#pragma once

#include <array>

#include "deviceConfig.h"
#include "buttons.h"
#include "joysticks.h"
#include "PicoXAC/detail/inputReport.h"
#include "detail/reportQueue.h"

namespace PicoXAC {

class InputController {
public:
    explicit InputController(const DeviceConfig& config);

    void begin();
    void task();

    bool press(Button button);
    bool release(Button button);

    bool press(DPad direction);
    bool release(DPad direction);

    bool setJoystickPosition(Joystick joystick, float x, float y);
    bool setJoystickX(Joystick joystick, float x);
    bool setJoystickY(Joystick joystick, float y);
    bool moveJoystickBy(Joystick joystick, float dx, float dy);
    bool resetJoystick(Joystick joystick);

private:
    bool setButton(Button button, bool pressed);
    bool setDPad(DPad direction, bool pressed);

    bool applyMapping(const ControllerMapping::MappedInput& mapping, bool pressed);

    bool updateReportButton(std::uint8_t hidButton, bool pressed);
    bool updateReportDPad(DPad direction, bool pressed);

    DeviceConfig config_;

    detail::inputReport currentReport_{};
    detail::ReportQueue<detail::inputReport> reportQueue_;
};

} // namespace PicoXAC
