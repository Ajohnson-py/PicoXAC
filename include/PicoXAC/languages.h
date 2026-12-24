#pragma once

#include <cstdint>

namespace PicoXAC {

enum class Language : uint16_t {
    ENGLISH_US = 0x0409,
    ENGLISH_UK = 0x0809,
    FRENCH_FR  = 0x040C,
    GERMAN_DE  = 0x0407,
    JAPANESE_JP = 0x0411,
    SPANISH_ES = 0x0C0A
};

} // namespace PicoXAC
