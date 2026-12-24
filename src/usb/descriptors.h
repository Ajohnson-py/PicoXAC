#pragma once

#include <cstdint>

extern const std::uint8_t report_descriptor_xac[];
extern const std::uint8_t config_report_descriptor[];
extern const std::uint8_t configuration_descriptor[];

#define REPORT_ID_CONFIG 1
#define REPORT_ID_COMMAND 2
