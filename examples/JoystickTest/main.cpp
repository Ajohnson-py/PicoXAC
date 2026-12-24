/**
 * @file main.cpp
 * @brief Demonstrates sequential joystick axis testing using PicoXAC.
 *
 * This example sweeps each joystick axis from -1.0 to 1.0 using
 * incremental position updates. After completing a sweep, the
 * joystick is reset to its neutral position before advancing
 * to the next axis.
 *
 * Non-blocking timing allows USB communication to remain responsive
 * throughout the testing sequence.
 */

#include <array>
#include <cstddef>
#include <cstdint>

#include "pico/stdlib.h"

#include "PicoXAC.h"

using namespace PicoXAC;

/**
 * @brief Identifies the joystick axis being tested.
 */
enum class Axis : std::uint8_t {
    X,
    Y
};

/**
 * @brief Represents the stages of the joystick testing sequence.
 */
enum class TestState : std::uint8_t {
    SWEEP,  // Incrementally move the selected axis across its range
    RESET,  // Return the current joystick to its neutral position
    PAUSE   // Wait before advancing to the next axis
};

/**
 * @brief Associates a joystick with an axis to be tested.
 */
struct AxisTest {
    Joystick joystick;
    Axis axis;
};

int main() {
    // Create a controller using the default device configuration
    DeviceConfig config;
    InputController controller(config);

    // Initialize the controller and USB device
    controller.begin();

    // Define the order in which joystick axes are tested
    constexpr std::array<AxisTest, 4> axisTests = {{
       {Joystick::LEFT,  Axis::X},
       {Joystick::LEFT,  Axis::Y},
       {Joystick::RIGHT, Axis::X},
       {Joystick::RIGHT, Axis::Y}
    }};

    // Time between successive position updates, in milliseconds
    constexpr std::uint32_t updateInterval = 50;

    // Time to wait after resetting a joystick, in milliseconds
    constexpr std::uint32_t pauseInterval = 1000;

    // Number of increments across the normalized axis range
    constexpr int stepCount = 40;

    // Begin by sweeping the first joystick axis
    TestState state = TestState::SWEEP;

    // Index of the joystick axis currently being tested
    std::size_t axisIndex = 0;

    // Current position increment within the sweep
    int step = 0;

    // Timestamp of the last successful input update or timed state transition, in milliseconds
    std::uint32_t lastUpdate = 0;

    while (true) {
        // Continuously service USB communication and process pending input reports
        controller.task();

        // Retrieve the elapsed time since system startup
        const std::uint32_t currentTime = to_ms_since_boot(get_absolute_time());

        // Retrieve the joystick and axis currently being tested
        const AxisTest& currentTest = axisTests[axisIndex];

        // Execute the current stage of the testing sequence
        switch (state) {
            case TestState::SWEEP: {
                // Wait for the next position update without blocking USB communication
                if (currentTime - lastUpdate < updateInterval) {
                    break;
                }

                // Convert the current step into a normalized position in the range
                // [-1.0, 1.0], using increments of 0.05
                const float position = -1.0f + static_cast<float>(step) / 20.0f;

                // Track whether the position update succeeds
                bool success = false;

                // Update only the axis currently being tested
                if (currentTest.axis == Axis::X) {
                    success = controller.setJoystickX(currentTest.joystick, position);
                }
                else {
                    success = controller.setJoystickY(currentTest.joystick, position);
                }

                // Advance the sweep only after a successful update. Unsuccessful
                // updates are retried on subsequent iterations.
                if (success) {
                    lastUpdate = currentTime;
                    step++;

                    // Transition to RESET after the final position
                    if (step > stepCount) {
                        state = TestState::RESET;
                    }
                }

                break;
            }

            case TestState::RESET: {
                // Return the current joystick to its neutral position before testing another axis.
                if (controller.resetJoystick(currentTest.joystick)) {
                    lastUpdate = currentTime;
                    state = TestState::PAUSE;
                }

                break;
            }

            case TestState::PAUSE: {
                // Allow the joystick to remain neutral before beginning the next axis test
                if (currentTime - lastUpdate < pauseInterval) {
                    break;
                }

                // Restart the sweep from the minimum position
                step = 0;

                // Advance to the next axis, wrapping around to the first axis after completing all tests
                axisIndex = (axisIndex + 1) % axisTests.size();

                // Restart the timing interval and begin the next sweep
                lastUpdate = currentTime;
                state = TestState::SWEEP;

                break;
            }
        }
    }
}
