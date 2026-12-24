/**
 * @file main.cpp
 * @brief Demonstrates sequential button testing using PicoXAC.
 *
 * This example cycles through 12 controller buttons, pressing and
 * releasing each button at 500 ms intervals. The controller's USB
 * task is continuously serviced to maintain communication while
 * input updates are scheduled using non-blocking timing.
 */

#include <array>
#include <cstddef>
#include <cstdint>

#include "pico/stdlib.h"

#include "PicoXAC.h"

using namespace PicoXAC;

int main()
{
    // Create a controller using the default device configuration
    DeviceConfig config;
    InputController controller(config);

    // Initialize the controller and USB device
    controller.begin();

    // Define the buttons to test in sequential order
    constexpr std::array<Button, 12> buttons = {
        Button::A,
        Button::B,
        Button::X,
        Button::Y,
        Button::RIGHT_BUMPER,
        Button::LEFT_BUMPER,
        Button::RIGHT_STICK,
        Button::LEFT_STICK,
        Button::X1,
        Button::X2,
        Button::VIEW,
        Button::MENU
    };

    // Time between successful input updates, in milliseconds
    constexpr std::uint32_t interval = 500;

    // Index of the button currently being tested
    std::size_t buttonIndex = 0;

    // Tracks whether the current button has been pressed
    bool buttonPressed = false;

    // Timestamp of the last successful input update, in milliseconds
    std::uint32_t lastUpdate = 0;

    while (true) {
        // Continuously service USB communication and process pending input reports
        controller.task();

        // Retrieve the elapsed time since system startup
        const std::uint32_t currentTime = to_ms_since_boot(get_absolute_time());

        // Use non-blocking timing so USB communication continues while waiting for the next input update
        if (currentTime - lastUpdate < interval) {
            continue;
        }

        // Retrieve the button currently being tested
        const Button currentButton = buttons[buttonIndex];

        if (!buttonPressed) {
            // Press the current button, and advance the state only if the input update succeeds
            if (controller.press(currentButton)) {
                buttonPressed = true;
                lastUpdate = currentTime;
            }
        }
        else {
            // Release the current button and if successful, advance to the next button and restart the timing interval
            if (controller.release(currentButton)) {
                buttonPressed = false;
                lastUpdate = currentTime;

                buttonIndex = (buttonIndex + 1) % buttons.size();
            }
        }
    }
}
