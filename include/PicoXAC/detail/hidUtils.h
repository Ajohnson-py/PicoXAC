#pragma once

#include <optional>
#include <cstdint>

#include "PicoXAC/buttons.h"
#include "PicoXAC/port.h"

namespace PicoXAC::detail {

[[nodiscard]] std::optional<std::uint8_t> getHidButton(Button button, Port port);

} // namespace PicoXAC::detail
