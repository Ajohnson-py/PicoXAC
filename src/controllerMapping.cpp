#include "PicoXAC/controllerMapping.h"

namespace PicoXAC {

ControllerMapping::ControllerMapping() {
    resetToDefaults();
}

ControllerMapping ControllerMapping::ControllerMapping::identity() {
    return ControllerMapping{};
}

bool ControllerMapping::map(Button source, Button target) {
    const auto sourceIndex = static_cast<std::size_t>(source);
    const auto targetIndex = static_cast<std::size_t>(target);

    if (sourceIndex >= BUTTON_COUNT || targetIndex >= BUTTON_COUNT) {
        return false;
    }

    buttons_[sourceIndex] = {
        true,
        {MappedInput::Type::BUTTON, static_cast<std::uint8_t>(target)}
    };

    return true;
}

bool ControllerMapping::map(Button source, DPad target) {
    const auto sourceIndex = static_cast<std::size_t>(source);
    const auto targetIndex = static_cast<std::size_t>(target);

    if (sourceIndex >= BUTTON_COUNT || targetIndex >= DPAD_COUNT) {
        return false;
    }

    buttons_[sourceIndex] = {
        true,
        {MappedInput::Type::DPAD, static_cast<std::uint8_t>(target)}
    };

    return true;
}

bool ControllerMapping::map(DPad source, DPad target) {
    const auto sourceIndex = static_cast<std::size_t>(source);
    const auto targetIndex = static_cast<std::size_t>(target);

    if (sourceIndex >= DPAD_COUNT || targetIndex >= DPAD_COUNT) {
        return false;
    }

    dpad_[sourceIndex] = {
        true,
        {MappedInput::Type::DPAD, static_cast<std::uint8_t>(target)}
    };

    return true;
}

bool ControllerMapping::map(DPad source, Button target) {
    const auto sourceIndex = static_cast<std::size_t>(source);
    const auto targetIndex = static_cast<std::size_t>(target);

    if (sourceIndex >= DPAD_COUNT || targetIndex >= BUTTON_COUNT) {
        return false;
    }

    dpad_[sourceIndex] = {
            true,
            {MappedInput::Type::BUTTON, static_cast<std::uint8_t>(target)}
    };

    return true;
}

bool ControllerMapping::unmap(Button input) {
    const auto index = static_cast<std::size_t>(input);

    if (index >= BUTTON_COUNT) {
        return false;
    }

    buttons_[index] = {};

    return true;
}

bool ControllerMapping::unmap(DPad input) {
    const auto index = static_cast<std::size_t>(input);

    if (index >= DPAD_COUNT) {
        return false;
    }

    dpad_[index] = {};

    return true;
}

std::optional<ControllerMapping::MappedInput> ControllerMapping::get(Button source) const {
    const auto index = static_cast<std::size_t>(source);

    if (index >= BUTTON_COUNT) {
        return std::nullopt;
    }

    const auto& entry = buttons_[index];

    if (!entry.mapped) {
        return std::nullopt;
    }

    return entry.target;
}

std::optional<ControllerMapping::MappedInput> ControllerMapping::get(DPad source) const {
    const auto index = static_cast<std::size_t>(source);

    if (index >= DPAD_COUNT) {
        return std::nullopt;
    }

    const auto& entry = dpad_[index];

    if (!entry.mapped) {
        return std::nullopt;
    }

    return entry.target;
}

void ControllerMapping::resetToDefaults() {
    buttons_.fill({});
    dpad_.fill({});

    for (std::size_t i = 0; i < BUTTON_COUNT; i++) {
        buttons_[i] = {
            true,
            {MappedInput::Type::BUTTON, static_cast<std::uint8_t>(i)}
        };
    }

    for (std::size_t i = 0; i < DPAD_COUNT; i++) {
        dpad_[i] = {
            true,
            {MappedInput::Type::DPAD, static_cast<std::uint8_t>(i)}
        };
    }
}

} // namespace PicoXAC
