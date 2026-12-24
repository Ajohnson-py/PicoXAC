# Accessibility

Accessibility is a central motivation behind PicoXAC. The project aims to make it easier for developers to build custom hardware and software that expand access to gaming for people with disabilities.

This document describes PicoXAC's accessibility goals, intended use, current limitations, and how users and contributors can report accessibility barriers.

## Accessibility Goals

The Xbox Adaptive Controller (XAC) enables people with disabilities to play games using alternative input devices. However, developing custom hardware and software to interface with the controller can require considerable knowledge of embedded systems, USB communication, and HID protocols.

PicoXAC aims to reduce that complexity by providing a reusable C++ interface for translating application-level inputs into Xbox Adaptive Controller-compatible USB HID reports.

The project aims to:

- Simplify the development of custom adaptive gaming hardware.
- Provide a consistent interface for sending button, D-pad, and joystick inputs.
- Support configurable input remapping to accommodate different input methods.
- Abstract low-level USB HID communication and report management.
- Encourage the development of alternative input devices and assistive technologies.
- Make its functionality accessible to developers through clear documentation and examples.

## Intended Use

PicoXAC is a development library intended to help developers create custom input devices and assistive gaming technologies.

It provides software components for:

- **Button input:** Programmatically press and release supported controller buttons.
- **D-pad input:** Send directional and diagonal inputs.
- **Joystick input:** Control analog joystick positions.
- **Input remapping:** Translate logical button and D-pad inputs into different destination inputs.
- **Port configuration:** Select the target Xbox Adaptive Controller port.
- **USB communication:** Manage HID reports and communication with the controller.

PicoXAC does not independently provide a complete alternative input device. Developers are responsible for implementing the hardware, sensors, software, or other input mechanisms that generate commands for the library.

## Input Support and Limitations

PicoXAC provides several logical input types, but not every input is supported by default.

### Trigger Mapping

The left and right triggers (`Button::LEFT_TRIGGER` and `Button::RIGHT_TRIGGER`) are not mapped by default.

To use them, developers must explicitly configure their destinations through `ControllerMapping`. They can be mapped to supported button or D-pad inputs.

This is necessary because PicoXAC's current HID implementation does not expose dedicated analog trigger inputs.

### Hardware and Software Compatibility

PicoXAC is designed for Raspberry Pi Pico boards supported by the Raspberry Pi Pico SDK.

Compatibility with a particular board, operating system, game, or Xbox Adaptive Controller configuration should be verified on the intended hardware.

PicoXAC does not guarantee that every game or application will recognize or support every input configuration.

### Complete Assistive Technology Solutions

PicoXAC provides an interface for communicating controller inputs. It does not independently implement features such as:

- Eye tracking or facial gesture recognition.
- Voice recognition.
- Switch scanning.
- Alternative keyboard or mouse interfaces.
- Custom sensor integration.
- Individualized accessibility configuration for games.

These capabilities can be developed separately and integrated with PicoXAC.

## Known Limitations

PicoXAC is an ongoing development project. Its compatibility and behavior should be evaluated in the context of the hardware and software used by each application.

In particular:

- Hardware compatibility should be verified on the intended Raspberry Pi board.
- USB HID behavior should be tested with the intended Xbox Adaptive Controller.
- Game compatibility depends on the game's supported inputs and accessibility features.
- Input remapping is limited to the destinations supported by the library.
- The project has not undergone a formal accessibility or usability evaluation.

These limitations do not prevent developers from building accessible solutions with PicoXAC, but they should be considered when designing and evaluating an implementation.

## Accessibility for Contributors

Contributions that improve accessibility are welcome.

When contributing, please:

- Consider how changes affect developers building assistive technologies.
- Keep public interfaces clear and predictable.
- Document input behavior, configuration requirements, and limitations.
- Include tests for hardware-independent functionality when appropriate.
- Avoid introducing unnecessary dependencies or complexity.
- Verify hardware-dependent changes on the intended hardware whenever possible.
- Report known compatibility limitations accurately.

Documentation improvements, bug reports, feature requests, and new input-mapping capabilities are particularly valuable.

## Reporting Accessibility Barriers

If you encounter an accessibility barrier, compatibility problem, or limitation that affects your ability to use or develop with PicoXAC, please report it through the project's GitHub issue tracker.

When reporting an issue, include as much relevant information as possible:

- The affected functionality.
- What you expected to happen.
- What actually happened.
- The hardware and Raspberry Pi Pico SDK version being used.
- Relevant operating system or Xbox Adaptive Controller information.
- Any available reproduction steps.

You do not need to disclose a disability or provide personal medical information to report an accessibility issue.

Suggestions from developers and people who use assistive technologies are welcome.

## Continuous Improvement

Accessibility is an ongoing consideration in the development of PicoXAC.

The project welcomes feedback from developers, people with disabilities, and the assistive technology community. Feedback and contributions will help identify limitations, improve existing functionality, and guide future development.

The goal is to make developing custom adaptive gaming technologies more approachable and to support a broader range of alternative input solutions.