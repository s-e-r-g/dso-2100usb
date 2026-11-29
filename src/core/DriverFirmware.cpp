// SPDX-License-Identifier: GPL-2.0-or-later
// Firmware extraction from the original driver. Checked against the DSO-2100 driver: of its
// record tables, the largest (320 records, 4 KB) is the firmware and the next the 8051 loader.

#include "core/DriverFirmware.hpp"

#include <array>
#include <cstdio>
#include <vector>

namespace Core
{

namespace
{

// one INTEL_HEX_RECORD of the Cypress EZ-USB driver kit, as the compiler laid it out
constexpr size_t  kRecordLen  = 22; // length, pad, address (LE), type, data[16], pad
constexpr size_t  kMaxDataLen = 16;
constexpr size_t  kAddressAt  = 2;
constexpr size_t  kTypeAt     = 4;
constexpr size_t  kDataAt     = 5;
constexpr uint8_t kTypeData   = 0;
constexpr uint8_t kTypeEof    = 1;
constexpr size_t  kMinRecords = 8; // shorter runs are chance matches in code or data

struct Table
{
    size_t start   = 0;
    size_t records = 0;
    size_t bytes   = 0;
};

// The table starting at `at`, if a valid run of records ending in end-of-file starts there.
Table ReadTable(std::span<const uint8_t> b, size_t at)
{
    Table t{at, 0, 0};
    for (size_t pos = at; pos + kRecordLen <= b.size(); pos += kRecordLen)
    {
        const uint8_t len  = b[pos];
        const uint8_t type = b[pos + kTypeAt];
        if (len > kMaxDataLen || (type != kTypeData && type != kTypeEof) ||
            (type == kTypeEof && len != 0))
        {
            return {};
        }
        ++t.records;
        t.bytes += len;
        if (type == kTypeEof)
        {
            return t;
        }
    }
    return {};
}

std::string ToHexLine(std::span<const uint8_t> record)
{
    const uint8_t len   = record[0];
    const uint8_t addLo = record[kAddressAt];
    const uint8_t addHi = record[kAddressAt + 1];
    const uint8_t type  = record[kTypeAt];

    std::array<char, 8> buf{};
    std::snprintf(buf.data(), buf.size(), ":%02X", len);
    std::string line = buf.data();
    auto        sum  = static_cast<uint8_t>(len + addHi + addLo + type);
    std::snprintf(buf.data(), buf.size(), "%02X%02X%02X", addHi, addLo, type);
    line += buf.data();
    for (size_t i = 0; i < len; ++i)
    {
        const uint8_t v = record[kDataAt + i];
        sum             = static_cast<uint8_t>(sum + v);
        std::snprintf(buf.data(), buf.size(), "%02X", v);
        line += buf.data();
    }
    std::snprintf(buf.data(), buf.size(), "%02X\n", static_cast<uint8_t>(-sum) & 0xffU);
    return line + buf.data();
}

}

std::string ExtractDriverFirmware(std::span<const uint8_t> driver)
{
    Table best;
    for (size_t at = 0; at + kRecordLen <= driver.size(); ++at)
    {
        const Table t = ReadTable(driver, at);
        if (t.records >= kMinRecords && t.bytes > best.bytes)
        {
            best = t;
            at += t.records * kRecordLen - 1; // the records inside are not tables of their own
        }
    }
    if (best.bytes == 0)
    {
        return {};
    }
    std::string hex;
    for (size_t r = 0; r < best.records; ++r)
    {
        hex += ToHexLine(driver.subspan(best.start + r * kRecordLen, kRecordLen));
    }
    return hex;
}

}
