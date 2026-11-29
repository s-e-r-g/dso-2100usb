// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// Takes the scope firmware out of the maker's Windows driver (dso21001.sys), so the firmware never
// has to be shipped with this program: each user reads it from their own copy of the driver.

#include <cstdint>
#include <span>
#include <string>

namespace Core
{

// The firmware as Intel HEX text, or an empty string when the file holds none.
// The driver stores EZ-USB loader tables as arrays of 22-byte records (length, address, type,
// 16 data bytes) ending in an end-of-file record; the largest such table is the firmware.
std::string ExtractDriverFirmware(std::span<const uint8_t> driver);

}
