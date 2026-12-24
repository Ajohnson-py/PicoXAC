#pragma once

#include <array>
#include <cstdint>
#include <cstddef>
#include <optional>

#include "buttons.h"

namespace PicoXAC {

class ControllerMapping {
public:
    static constexpr std::size_t BUTTON_COUNT = 14;
    static constexpr std::size_t DPAD_COUNT = 8;

    struct MappedInput {
        enum class Type : std::uint8_t {
            BUTTON,
            DPAD
        };

        Type type = Type::BUTTON;
        std::uint8_t value = 0;
    };

    ControllerMapping();

    static ControllerMapping identity();

    bool map(Button source, Button target);
    bool map(Button source, DPad target);

    bool map(DPad source, DPad target);
    bool map(DPad source, Button target);

    bool unmap(Button input);
    bool unmap(DPad input);

    [[nodiscard]] std::optional<MappedInput> get(Button source) const;
    [[nodiscard]] std::optional<MappedInput> get(DPad source) const;

    void resetToDefaults();

private:
    struct MappingEntry {
        bool mapped = false;
        MappedInput target{};
    };

    std::array<MappingEntry, BUTTON_COUNT> buttons_{};
    std::array<MappingEntry, DPAD_COUNT> dpad_{};
};

} // namespace PicoXAC
