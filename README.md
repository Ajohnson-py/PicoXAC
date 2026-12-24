# PicoXAC

>A modern embedded C++ library for interfacing with the Xbox Adaptive Controller using
Raspberry Pi Pico.

PicoXAC provides a high-level, configurable interface for translating digital
and analog inputs into Xbox Adaptive Controller-compatible HID reports,
abstracting away low-level USB communication and report management.

## Features

- **Modern C++** — Built using C++17.
- **USB HID abstraction** — No direct TinyUSB interaction required.
- **Button input** — Press and release controller buttons.
- **D-pad input** — Send directional and diagonal inputs.
- **Analog joystick input** — Control individual axes or both axes simultaneously.
- **Input remapping** — Map buttons and D-pad directions to different inputs.
- **Port configuration** — Configure the target Xbox Adaptive Controller port.
- **Report queuing** — Manage pending HID reports.
- **Non-blocking operation** — Service USB communication from the main loop.
- **Configurable device information** — Customize USB device identifiers and strings.
- **CMake integration** — Integrate PicoXAC into existing Pico SDK projects.
- **MIT licensed** — Permissive licensing for personal and commercial projects.

## Motivation

The Xbox Adaptive Controller makes gaming more accessible by allowing users
to connect alternative input devices.

PicoXAC is designed to simplify the development of custom assistive gaming
hardware and software by providing a reusable interface for translating
external inputs into controller actions.

Rather than requiring every project to implement its own HID descriptors,
USB communication, input mapping, and report management, PicoXAC
encapsulates these responsibilities in a single library.

## Requirements

### Hardware

- Raspberry Pi Pico 2 or a compatible board supported by the Pico SDK.
- A USB connection to the target device.
- Xbox Adaptive Controller for intended hardware integration.

### Software

- C++17-compatible compiler.
- CMake 3.30 or newer.
- Raspberry Pi Pico SDK.
- TinyUSB, provided through the Pico SDK.
- Git.

## Installation

### 1. Add PicoXAC to your project

Clone the repository into your project's `lib` directory:

```bash
git clone --recurse-submodules https://github.com/Ajohnson-py/PicoXAC.git lib/PicoXAC
```

Alternatively, add it as a Git submodule:

```bash
git submodule add https://github.com/Ajohnson-py/PicoXAC.git lib/PicoXAC
```

### 2. Configure CMake

Initialize the Pico SDK before adding PicoXAC to your project.

```cmake
cmake_minimum_required(VERSION 3.30)

include(pico_sdk_import.cmake)

project(MyProject LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

pico_sdk_init()

add_subdirectory(lib/PicoXAC)

add_executable(MyProject
    main.cpp
)

target_link_libraries(MyProject PRIVATE
    PicoXAC
    pico_stdlib
)

pico_add_extra_outputs(MyProject)
```

PicoXAC manages its internal TinyUSB dependency. Applications do not need
to link TinyUSB directly unless they use its API independently.

## Quick Start

Include the umbrella header:

```cpp
#include "PicoXAC.h"
```

Create an `InputController`, initialize it, and continuously service its USB
task.

The following example alternates between pressing and releasing the A button
every 500 milliseconds without blocking USB communication.

```cpp
#include <cstdint>

#include "pico/stdlib.h"

#include "PicoXAC.h"

using namespace PicoXAC;

int main()
{
    DeviceConfig config;
    InputController controller(config);

    controller.begin();

    constexpr std::uint32_t interval = 500;

    std::uint32_t lastUpdate = 0;
    bool pressed = false;

    while (true) {
        controller.task();

        const std::uint32_t currentTime = to_ms_since_boot(get_absolute_time());

        if (currentTime - lastUpdate < interval) {
            continue;
        }

        bool success;
        
        if (pressed) {
            success = controller.release(Button::A);
        } 
        else {
            success = controller.press(Button::A);
        }

        if (success) {
            pressed = !pressed;
            lastUpdate = currentTime;
        }
    }
}
```

`controller.task()` should be called frequently to service USB communication
and pending reports.

## API Overview

All public PicoXAC types are available through the `PicoXAC` namespace.

### Device Configuration

`DeviceConfig` stores the configuration used to initialize an
`InputController`.

Supported configuration includes:

| Method | Description |
| --- | --- |
| `setVID()` | Set the USB vendor ID. |
| `setPID()` | Set the USB product ID. |
| `setLanguage()` | Set the USB string language. |
| `setManufacturer()` | Set the manufacturer string. |
| `setProductName()` | Set the product string. |
| `setControllerMapping()` | Set the logical input mapping. |
| `setPort()` | Select the target controller port. |

Example:

```cpp
DeviceConfig config;

config.setManufacturer("My Organization");
config.setProductName("Custom Input Controller");
config.setPort(Port::LEFT);

InputController controller(config);
controller.begin();
```

Corresponding getters are available for each configuration property.

### Button Input

Press and release individual buttons:

```cpp
controller.press(Button::A);
controller.release(Button::A);
```

Supported logical button identifiers:

| Category | Buttons |
| --- | --- |
| Face buttons | `A`, `B`, `X`, `Y` |
| Bumpers | `LEFT_BUMPER`, `RIGHT_BUMPER` |
| Stick buttons | `LEFT_STICK`, `RIGHT_STICK` |
| Auxiliary buttons | `X1`, `X2` |
| System buttons | `VIEW`, `MENU` |
| Triggers | `LEFT_TRIGGER`, `RIGHT_TRIGGER` |

**Trigger mapping**

The left and right triggers are not mapped by default. To use them, explicitly map `Button::LEFT_TRIGGER` and `Button::RIGHT_TRIGGER` to supported destination inputs using `ControllerMapping`.

This is necessary because the Xbox Adaptive Controller does not expose dedicated analog trigger inputs through the interface used by PicoXAC.

### D-Pad Input

The D-pad supports eight directions and a neutral position.

```cpp
controller.press(DPad::UP);
controller.release(DPad::UP);
```

Available directions:

| Identifier | Direction |
| --- | --- |
| `UP` | Up |
| `UP_RIGHT` | Up-right |
| `RIGHT` | Right |
| `DOWN_RIGHT` | Down-right |
| `DOWN` | Down |
| `DOWN_LEFT` | Down-left |
| `LEFT` | Left |
| `UP_LEFT` | Up-left |
| `NEUTRAL` | Neutral |

### Joystick Input

Joystick positions use normalized floating-point values in the range
`[-1.0, 1.0]`.

Set both axes:

```cpp
controller.setJoystickPosition(
    Joystick::LEFT,
    0.5f,
    -0.5f
);
```

Set individual axes:

```cpp
controller.setJoystickX(Joystick::LEFT, 1.0f);
controller.setJoystickY(Joystick::RIGHT, -1.0f);
```

Move relative to the current position:

```cpp
controller.moveJoystickBy(
    Joystick::LEFT,
    0.1f,
    0.2f
);
```

Return a joystick to its neutral position:

```cpp
controller.resetJoystick(Joystick::LEFT);
```

| Value | Meaning |
| --- | --- |
| `-1.0f` | Minimum position |
| `0.0f` | Neutral position |
| `1.0f` | Maximum position |

### Input Remapping

`ControllerMapping` allows logical inputs to be translated into different
destination inputs without changing application-level input handling.

Create a mapping and configure the controller:

```cpp
ControllerMapping mapping;

mapping.map(Button::A, Button::B);
mapping.map(Button::X, DPad::UP);
mapping.map(DPad::DOWN, Button::Y);

DeviceConfig config;
config.setControllerMapping(mapping);

InputController controller(config);
controller.begin();
```

Supported mapping operations:

| Source | Destination |
| --- | --- |
| Button | Button |
| Button | D-pad |
| D-pad | Button |
| D-pad | D-pad |

Restore the default mapping:

```cpp
mapping.resetToDefaults();
```

Unmap an input:

```cpp
mapping.unmap(Button::A);
```

Inspect a mapping:

```cpp
const std::optional<ControllerMapping::MappedInput> result = mapping.get(Button::A);

if (result.has_value()) {
    // Process the mapped destination.
}
```

Mapping and unmapping operations return a boolean indicating their result.
Configure mappings before constructing the `InputController`.

### Port Configuration

Select the target Xbox Adaptive Controller port using `Port`.

```cpp
DeviceConfig config;

config.setPort(Port::RIGHT);
```

Available values:

- `Port::LEFT`
- `Port::RIGHT`

Port selection is handled internally when translating supported logical
button inputs into HID button usages.

## Examples

The `examples/` directory contains standalone Pico SDK applications
demonstrating PicoXAC functionality.

| Example | Description |
| --- | --- |
| `ButtonTest` | Sequentially presses and releases supported buttons. |
| `JoystickTest` | Sweeps individual joystick axes across their normalized range. |

### Build the examples

Enable examples using the `PICOXAC_BUILD_EXAMPLES` CMake option:

```bash
cmake -S . -B build -DPICOXAC_BUILD_EXAMPLES=ON
```

Build all configured targets:

```bash
cmake --build build
```

Or build an individual example:

```bash
cmake --build build --target ButtonTest
```

```bash
cmake --build build --target JoystickTest
```

The Pico SDK generates firmware outputs for deployment to the target board.

## Architecture

PicoXAC separates its public input interface from its internal USB
implementation.

```text
Application
    |
    v
InputController
    |
    +-- DeviceConfig
    |       |
    |       +-- ControllerMapping
    |       +-- Port
    |
    +-- Input processing
    |       |
    |       +-- HID report state
    |       +-- Report queue
    |
    v
USB implementation
    |
    +-- HID descriptors
    +-- TinyUSB
    |
    v
USB device
```

### Core components

| Component | Responsibility |
| --- | --- |
| `InputController` | Processes inputs and manages controller reports. |
| `DeviceConfig` | Stores device configuration. |
| `ControllerMapping` | Translates logical inputs. |
| `ReportQueue` | Stores pending input reports. |
| `InputReport` | Represents HID report data. |
| `UsbDevice` | Manages USB initialization and communication. |
| `HidUtils` | Translates logical inputs into HID usages. |

### Project Structure

```text
PicoXAC/
├── include/
│   ├── PicoXAC.h
│   └── PicoXAC/
│       ├── detail/
│       ├── buttons.h
│       ├── controllerMapping.h
│       ├── deviceConfig.h
│       ├── inputController.h
│       ├── joysticks.h
│       ├── languages.h
│       └── port.h
├── src/
│   ├── detail/
│   ├── usb/
│   ├── controllerMapping.cpp
│   ├── deviceConfig.cpp
│   └── inputController.cpp
├── examples/
│   ├── ButtonTest/
│   └── JoystickTest/
├── tests/
├── ACCESSIBILITY.md
├── CMakeLists.txt
├── LICENSE
└── README.md
```

### Public and Internal Interfaces

Applications can include the complete public interface:

```cpp
#include "PicoXAC.h"
```

Individual public headers may also be included when appropriate.

Implementation-specific components are organized separately from the
primary public API. Applications should not rely on internal implementation
details, which may change between releases.

## Testing

Hardware-independent components can be tested using the native C++ test
configuration.

Configure the test build:

```bash
cmake -S tests -B build-tests
```

Compile the tests:

```bash
cmake --build build-tests
```

Run the tests:

```bash
ctest --test-dir build-tests --output-on-failure
```

The test suite covers components including:

- Controller mapping.
- Report queue behavior.
- HID button mapping and input validation.

Native unit tests do not replace physical hardware integration testing.

## Compatibility

PicoXAC is designed around the Raspberry Pi Pico SDK and USB HID.

Compatibility with a particular board, operating system, Xbox console,
or Xbox Adaptive Controller configuration should be established through
testing on the intended hardware.

## Contributing

Contributions, bug reports, feature requests, and documentation
improvements are welcome.

When contributing:

- Follow the existing C++ naming and formatting conventions.
- Keep public interfaces independent of unnecessary implementation details.
- Add or update tests when modifying hardware-independent functionality.
- Document changes to public behavior.
- Verify embedded changes on the relevant hardware when possible.

## License

PicoXAC is licensed under the [MIT License](LICENSE).

Copyright (c) 2026 PicoXAC contributors.
