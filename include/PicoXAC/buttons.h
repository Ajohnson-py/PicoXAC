#pragma once

#include <cstdint>

namespace PicoXAC {

enum class Button : std::uint8_t {
    A = 0,
    B,
    X,
    Y,

    RIGHT_BUMPER,
    LEFT_BUMPER,

    RIGHT_STICK,
    LEFT_STICK,

    X1,
    X2,

    VIEW,
    MENU,

    // Requires one of the other buttons to be mapped to the corresponding trigger
    RIGHT_TRIGGER,
    LEFT_TRIGGER
};

enum class DPad : std::uint8_t {
    UP = 0,
    UP_RIGHT,
    RIGHT,
    DOWN_RIGHT,
    DOWN,
    DOWN_LEFT,
    LEFT,
    UP_LEFT,
    NEUTRAL
};

} // namespace PicoXAC
