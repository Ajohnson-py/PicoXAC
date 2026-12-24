#include "PicoXAC/inputController.h"

#include <cstdint>
#include <algorithm>
#include <cmath>

#include "USB/usbDevice.h"
#include "PicoXAC/detail/hidUtils.h"

namespace PicoXAC {

InputController::InputController(const DeviceConfig& config)
    : config_(config) {}

void InputController::begin() {
    UsbDevice::initialize(config_);
}

void InputController::task() {
    UsbDevice::task();

    const detail::inputReport* report = reportQueue_.front();

    if (report == nullptr) {
        return;
    }

    // Remove the report only if usb accepts it
    if (UsbDevice::sendReport(*report)) {
        reportQueue_.dequeue();
    }
}

bool InputController::press(Button button) {
    return setButton(button, true);
}

bool InputController::release(Button button) {
    return setButton(button, false);
}

bool InputController::press(DPad direction) {
    return setDPad(direction, true);
}

bool InputController::release(DPad direction) {
    return setDPad(direction, false);
}

bool InputController::setJoystickPosition(Joystick joystick, float x, float y) {
    if (!std::isfinite(x) || !std::isfinite(y)) {
        return false;
    }

    x = std::clamp(x, -1.0f, 1.0f);
    y = std::clamp(y, -1.0f, 1.0f);

    const auto xValue = static_cast<std::uint8_t>(std::round((x + 1.0f) * 127.5f));
    const auto yValue = static_cast<std::uint8_t>(std::round((y + 1.0f) * 127.5f));

    detail::inputReport newReport = currentReport_;

    switch (joystick) {
        case Joystick::LEFT: {
            newReport.x = xValue;
            newReport.y = yValue;
            break;
        }

        case Joystick::RIGHT: {
            newReport.rx = xValue;
            newReport.ry = yValue;
            break;
        }

        default:
            return false;
    }

    if (newReport.x == currentReport_.x &&
        newReport.y == currentReport_.y &&
        newReport.rx == currentReport_.rx &&
        newReport.ry == currentReport_.ry) {
        return true;
    }

    if (!reportQueue_.enqueue(newReport)) {
        return false;
    }

    currentReport_ = newReport;
    return true;
}

bool InputController::setJoystickX(Joystick joystick, float x) {
    switch (joystick) {
        case Joystick::LEFT: {
            const auto y = (static_cast<float>(currentReport_.y) / 127.5f) - 1.0f;
            return setJoystickPosition(joystick, x, y);
        }

        case Joystick::RIGHT: {
            const auto y = (static_cast<float>(currentReport_.ry) / 127.5f) - 1.0f;
            return setJoystickPosition(joystick, x, y);
        }

        default:
            return false;
    }
}

bool InputController::setJoystickY(Joystick joystick, float y) {
    switch (joystick) {
        case Joystick::LEFT: {
            const auto x = (static_cast<float>(currentReport_.x) / 127.5f) - 1.0f;
            return setJoystickPosition(joystick, x, y);
        }

        case Joystick::RIGHT: {
            const auto x = (static_cast<float>(currentReport_.rx) / 127.5f) - 1.0f;
            return setJoystickPosition(joystick, x, y);
        }

        default:
            return false;
    }
}

bool InputController::moveJoystickBy(Joystick joystick, float dx, float dy) {
    switch (joystick) {
        case Joystick::LEFT: {
            const auto x = (static_cast<float>(currentReport_.x) / 127.5f) - 1.0f;
            const auto y = (static_cast<float>(currentReport_.y) / 127.5f) - 1.0f;

            return setJoystickPosition(joystick, x + dx, y + dy);
        }

        case Joystick::RIGHT: {
            const auto x = (static_cast<float>(currentReport_.rx) / 127.5f) - 1.0f;
            const auto y = (static_cast<float>(currentReport_.ry) / 127.5f) - 1.0f;

            return setJoystickPosition(joystick, x + dx, y + dy);
        }

        default:
            return false;
    }
}

bool InputController::resetJoystick(Joystick joystick) {
    return setJoystickPosition(joystick, 0.0f, 0.0f);
}

bool InputController::setButton(Button button, bool pressed) {
    // Validate the logical button
    const auto buttonValue = static_cast<std::uint8_t>(button);

    if (buttonValue >= ControllerMapping::BUTTON_COUNT) {
        return false;
    }

    // Ensure button is mapped
    const auto targetMapping = config_.getControllerMapping().get(button);

    if (!targetMapping.has_value()) {
        return false;
    }

    return applyMapping(*targetMapping, pressed);
}

bool InputController::setDPad(DPad direction, bool pressed) {
    // Validate the logical button
    const auto dPadValue = static_cast<std::uint8_t>(direction);

    if (dPadValue >= ControllerMapping::DPAD_COUNT) {
        return false;
    }

    // Ensure button is mapped
    const auto targetMapping = config_.getControllerMapping().get(direction);

    if (!targetMapping.has_value()) {
        return false;
    }

    return applyMapping(*targetMapping, pressed);
}

bool InputController::applyMapping(const ControllerMapping::MappedInput& mapping, bool pressed) {
    switch (mapping.type) {
        case ControllerMapping::MappedInput::Type::BUTTON: {
            const auto target = static_cast<Button>(mapping.value);

            const auto hidButton = detail::getHidButton(target, config_.getPort());

            if (!hidButton.has_value()) {
                return false;
            }

            return updateReportButton(*hidButton, pressed);
        }

        case ControllerMapping::MappedInput::Type::DPAD: {
            if (mapping.value >= ControllerMapping::DPAD_COUNT) {
                return false;
            }

            const auto target = static_cast<DPad>(mapping.value);

            return updateReportDPad(target, pressed);
        }

        default:
            return false;
    }
}

bool InputController::updateReportButton(std::uint8_t hidButton, bool pressed) {
    if (hidButton == 0 || hidButton > 12) {
        return false;
    }

    const std::uint8_t index = (hidButton - 1) / 8;
    const std::uint8_t bit = (hidButton - 1) % 8;
    const auto mask = static_cast<std::uint8_t>(1u << bit);

    detail::inputReport newReport = currentReport_;

    if (pressed) {
        newReport.buttons[index] |= mask;
    }
    else {
        newReport.buttons[index] &= static_cast<std::uint8_t>(~mask);
    }

    if (newReport.buttons[index] == currentReport_.buttons[index]) {
        return true;
    }

    if (!reportQueue_.enqueue(newReport)) {
        return false;
    }

    currentReport_ = newReport;
    return true;
}

bool InputController::updateReportDPad(DPad direction, bool pressed) {
    const auto hat = static_cast<std::uint8_t>(direction);
    const auto neutral = static_cast<std::uint8_t>(DPad::NEUTRAL);

    if (hat >= ControllerMapping::DPAD_COUNT) {
        return false;
    }

    detail::inputReport newReport = currentReport_;

    if (pressed) {
        newReport.hat = hat;
    }
    else if (currentReport_.hat == hat) {
        newReport.hat = neutral;
    }

    if (newReport.hat == currentReport_.hat) {
        return true;
    }

    if (!reportQueue_.enqueue(newReport)) {
        return false;
    }

    currentReport_ = newReport;
    return true;
}

} // namespace PicoXAC
