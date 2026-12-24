
#include "PicoXAC/controllerMapping.h"

#include <cassert>
#include <iostream>
#include <optional>

int main() {
    using namespace PicoXAC;

    ControllerMapping mapping{};

    // Test default constructor
    for (std::uint8_t i = 0; i < ControllerMapping::BUTTON_COUNT; i++) {
        const Button button = static_cast<Button>(i);
        const std::optional<ControllerMapping::MappedInput> result = mapping.get(button);

        assert(result.has_value());
        assert(result->type == ControllerMapping::MappedInput::Type::BUTTON);
        assert(result->value == i);
    }

    for (std::uint8_t i = 0; i < ControllerMapping::DPAD_COUNT; i++) {
        const DPad direction = static_cast<DPad>(i);
        const std::optional<ControllerMapping::MappedInput> result = mapping.get(direction);

        assert(result.has_value());
        assert(result->type == ControllerMapping::MappedInput::Type::DPAD);
        assert(result->value == i);
    }

    // Test Button -> Button mapping
    assert(mapping.map(Button::A, Button::B));

    std::optional<ControllerMapping::MappedInput> result = mapping.get(Button::A);

    assert(result.has_value());
    assert(result->type == ControllerMapping::MappedInput::Type::BUTTON);
    assert(result->value == static_cast<std::uint8_t>(Button::B));

    // Test Button -> DPad mapping
    assert(mapping.map(Button::X, DPad::UP));

    result = mapping.get(Button::X);

    assert(result.has_value());
    assert(result->type == ControllerMapping::MappedInput::Type::DPAD);
    assert(result->value == static_cast<std::uint8_t>(DPad::UP));

    // Test DPad -> DPad mapping
    assert(mapping.map(DPad::LEFT, DPad::RIGHT));

    result = mapping.get(DPad::LEFT);

    assert(result.has_value());
    assert(result->type == ControllerMapping::MappedInput::Type::DPAD);
    assert(result->value == static_cast<std::uint8_t>(DPad::RIGHT));

    // Test DPad -> Button mapping
    assert(mapping.map(DPad::DOWN, Button::A));

    result = mapping.get(DPad::DOWN);

    assert(result.has_value());
    assert(result->type == ControllerMapping::MappedInput::Type::BUTTON);
    assert(result->value == static_cast<std::uint8_t>(Button::A));

    // Test remapping an existing input
    assert(mapping.map(Button::A, Button::Y));

    result = mapping.get(Button::A);

    assert(result.has_value());
    assert(result->type == ControllerMapping::MappedInput::Type::BUTTON);
    assert(result->value == static_cast<std::uint8_t>(Button::Y));

    // Test unmapping a button
    assert(mapping.unmap(Button::A));
    assert(!mapping.get(Button::A).has_value());

    // Test unmapping an already-unmapped button
    assert(mapping.unmap(Button::A));

    // Test unmapping a D-pad direction
    assert(mapping.unmap(DPad::LEFT));
    assert(!mapping.get(DPad::LEFT).has_value());

    // Test unmapping an already-unmapped D-pad direction
    assert(mapping.unmap(DPad::LEFT));

    // Test identity()
    ControllerMapping identity = ControllerMapping::identity();

    for (std::uint8_t i = 0; i < ControllerMapping::BUTTON_COUNT; i++) {
        const Button button = static_cast<Button>(i);
        const std::optional<ControllerMapping::MappedInput> identityResult = identity.get(button);

        assert(identityResult.has_value());
        assert(identityResult->type == ControllerMapping::MappedInput::Type::BUTTON);
        assert(identityResult->value == i);
    }

    for (std::uint8_t i = 0; i < ControllerMapping::DPAD_COUNT; i++) {
        const DPad direction = static_cast<DPad>(i);
        const std::optional<ControllerMapping::MappedInput> identityResult = identity.get(direction);

        assert(identityResult.has_value());
        assert(identityResult->type == ControllerMapping::MappedInput::Type::DPAD);
        assert(identityResult->value == i);
    }

    mapping.resetToDefaults();

    for (std::uint8_t i = 0; i < ControllerMapping::BUTTON_COUNT; i++) {
        const Button button = static_cast<Button>(i);
        const std::optional<ControllerMapping::MappedInput> resetResult = mapping.get(button);

        assert(resetResult.has_value());
        assert(resetResult->type == ControllerMapping::MappedInput::Type::BUTTON);
        assert(resetResult->value == i);
    }

    for (std::uint8_t i = 0; i < ControllerMapping::DPAD_COUNT; i++) {
        const DPad direction = static_cast<DPad>(i);
        const std::optional<ControllerMapping::MappedInput> resetResult = mapping.get(direction);

        assert(resetResult.has_value());
        assert(resetResult->type == ControllerMapping::MappedInput::Type::DPAD);
        assert(resetResult->value == i);
    }

    // Test invalid button inputs
    const Button invalidButton = static_cast<Button>(255);

    assert(!mapping.map(invalidButton, Button::A));
    assert(!mapping.map(Button::A, invalidButton));
    assert(!mapping.get(invalidButton).has_value());
    assert(!mapping.unmap(invalidButton));

    // Test invalid D-pad inputs
    const DPad invalidDPad = static_cast<DPad>(255);

    assert(!mapping.map(invalidDPad, DPad::UP));
    assert(!mapping.map(DPad::UP, invalidDPad));
    assert(!mapping.map(invalidDPad, Button::A));
    assert(!mapping.map(Button::A, invalidDPad));
    assert(!mapping.get(invalidDPad).has_value());
    assert(!mapping.unmap(invalidDPad));

    // Test neutral D-pad rejection.
    assert(!mapping.map(DPad::NEUTRAL, DPad::UP));
    assert(!mapping.map(DPad::UP, DPad::NEUTRAL));
    assert(!mapping.map(DPad::NEUTRAL, Button::A));

    assert(!mapping.get(DPad::NEUTRAL).has_value());
    assert(!mapping.unmap(DPad::NEUTRAL));

    std::cout << "All ControllerMapping tests passed!\n";

    return 0;
}
