#include "PicoXAC/detail/hidUtils.h"

#include <array>
#include <cstddef>

namespace PicoXAC::detail {

namespace {

constexpr std::size_t BUTTON_COUNT = 14;

constexpr std::array<std::uint8_t, BUTTON_COUNT> LEFT_PORT_BUTTONS = {
    5,  // A
    6,  // B
    11, // X
    12, // Y
    10, // RIGHT_BUMPER
    4,  // LEFT_BUMPER
    9,  // RIGHT_STICK
    3,  // LEFT_STICK
    1,  // X1
    2,  // X2
    7,  // VIEW
    8,  // MENU
    0,  // RIGHT_TRIGGER
    0   // LEFT_TRIGGER
};

constexpr std::array<std::uint8_t, BUTTON_COUNT> RIGHT_PORT_BUTTONS = {
    11, // A
    12, // B
    5,  // X
    6,  // Y
    4,  // RIGHT_BUMPER
    10, // LEFT_BUMPER
    3,  // RIGHT_STICK
    9,  // LEFT_STICK
    7,  // X1
    8,  // X2
    1,  // VIEW
    2,  // MENU
    0,  // RIGHT_TRIGGER
    0   // LEFT_TRIGGER
};

} // namespace

std::optional<std::uint8_t> getHidButton(Button button, Port port) {
    const auto index = static_cast<std::size_t>(button);

    if (index >= BUTTON_COUNT) {
        return std::nullopt;
    }

    std::uint8_t hidButton = 0;

    switch (port) {
        case Port::LEFT:
            hidButton = LEFT_PORT_BUTTONS[index];
            break;

        case Port::RIGHT:
            hidButton = RIGHT_PORT_BUTTONS[index];
            break;

        default:
            return std::nullopt;
    }

    if (hidButton == 0 || hidButton > 12) {
        return std::nullopt;
    }

    return hidButton;
}

} // namespace PicoXAC::detail
