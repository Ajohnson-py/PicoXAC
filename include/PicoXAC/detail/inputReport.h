#pragma once

#include <cstdint>

namespace PicoXAC::detail {

struct inputReport {
    std::uint8_t x = 128;
    std::uint8_t y = 128;
    std::uint8_t rx = 128;
    std::uint8_t ry = 128;

    std::uint8_t hat = 8;

    std::uint8_t buttons[2] = {};
};

static_assert(sizeof(inputReport) == 7);

} // namespace PicoXAC::detail
