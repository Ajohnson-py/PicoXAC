
#include "PicoXAC/detail/hidUtils.h"

#include <array>
#include <cassert>
#include <cstdint>
#include <optional>

using PicoXAC::Button;
using PicoXAC::Port;
using PicoXAC::detail::getHidButton;

int main() {
    constexpr std::size_t BUTTON_COUNT = 14;

    // Expected HID button mappings for the left port.
    constexpr std::array<std::uint8_t, BUTTON_COUNT> LEFT_PORT_EXPECTED = {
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

    // Expected HID button mappings for the right port.
    constexpr std::array<std::uint8_t, BUTTON_COUNT> RIGHT_PORT_EXPECTED = {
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

    // Test all button mappings on both ports.
    for (std::size_t i = 0; i < BUTTON_COUNT; ++i) {
        const Button button = static_cast<Button>(i);

        const std::optional<std::uint8_t> leftResult = getHidButton(button, Port::LEFT);

        const std::optional<std::uint8_t> rightResult = getHidButton(button, Port::RIGHT);

        if (LEFT_PORT_EXPECTED[i] == 0) {
            assert(!leftResult);
        }
        else {
            assert(leftResult);
            assert(*leftResult == LEFT_PORT_EXPECTED[i]);
        }

        if (RIGHT_PORT_EXPECTED[i] == 0) {
            assert(!rightResult);
        }
        else {
            assert(rightResult);
            assert(*rightResult == RIGHT_PORT_EXPECTED[i]);
        }
    }

    // Test invalid button values.
    assert(!getHidButton(static_cast<Button>(BUTTON_COUNT), Port::LEFT));
    assert(!getHidButton(static_cast<Button>(BUTTON_COUNT), Port::RIGHT));

    assert(!getHidButton(static_cast<Button>(255), Port::LEFT));
    assert(!getHidButton(static_cast<Button>(255), Port::RIGHT));

    // Test invalid port values.
    assert(!getHidButton(Button::A, static_cast<Port>(255)));

    return 0;
}
