// SPDX-License-Identifier: GPL-2.0-or-later
// Firmware extraction from the maker's driver: the program must find the right table, because a
// wrong one would upload the 8051 loader or random bytes to the scope.

#include "core/DriverFirmware.hpp"
#include "core/IntelHex.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>

namespace
{

// Appends a table of `count` data records of `len` bytes each, then an end-of-file record.
void AddTable(std::vector<uint8_t>& b, size_t count, uint8_t len, uint8_t fill)
{
    for (size_t r = 0; r <= count; ++r)
    {
        const bool           eof  = r == count;
        const auto           addr = static_cast<uint16_t>(r * len);
        std::vector<uint8_t> rec(22, 0);
        rec[0] = eof ? 0 : len;
        rec[2] = static_cast<uint8_t>(addr & 0xffU);
        rec[3] = static_cast<uint8_t>(addr >> 8U);
        rec[4] = eof ? 1 : 0;
        for (size_t i = 0; !eof && i < len; ++i)
        {
            rec[5 + i] = fill;
        }
        b.insert(b.end(), rec.begin(), rec.end());
    }
}

std::vector<uint8_t> ReadFile(const std::filesystem::path& p)
{
    std::ifstream in(p, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

}

// The driver holds the loader and the firmware: the bigger table is the firmware.
TEST(DriverFirmware, PicksTheLargestTable)
{
    std::vector<uint8_t> b(100, 0xCC); // code before the tables
    AddTable(b, 9, 8, 0x11);           // loader: 72 bytes
    b.insert(b.end(), 37, 0xCC);
    AddTable(b, 12, 16, 0x22); // firmware: 192 bytes
    b.insert(b.end(), 50, 0xCC);

    const std::string hex  = Core::ExtractDriverFirmware(b);
    const auto        segs = Core::ParseIntelHex(hex);
    ASSERT_EQ(segs.size(), 1U);
    EXPECT_EQ(segs[0].address, 0U);
    EXPECT_EQ(segs[0].data, std::vector<uint8_t>(192, 0x22));
}

// A file that is not the driver must give nothing, not a guess.
TEST(DriverFirmware, OtherFilesGiveNothing)
{
    std::vector<uint8_t> b(4096);
    for (size_t i = 0; i < b.size(); ++i)
    {
        b[i] = static_cast<uint8_t>(i * 37U + 11U);
    }
    EXPECT_TRUE(Core::ExtractDriverFirmware(b).empty());
    EXPECT_TRUE(Core::ExtractDriverFirmware({}).empty());
}

// With the real driver at hand (never in the repository: it belongs to the maker), the result
// must be exactly the firmware that is known to work.
TEST(DriverFirmware, MatchesTheKnownFirmware)
{
    const std::filesystem::path dir(DSO_DRIVERS_DIR);
    if (!std::filesystem::exists(dir / "dso21001.sys") ||
        !std::filesystem::exists(dir / "dso2100-firmware.hex"))
    {
        GTEST_SKIP() << "no local copy of the maker's driver";
    }
    const auto        sys   = ReadFile(dir / "dso21001.sys");
    const auto        known = ReadFile(dir / "dso2100-firmware.hex");
    const std::string hex   = Core::ExtractDriverFirmware(sys);
    EXPECT_EQ(Core::ParseIntelHex(hex)[0].data,
              Core::ParseIntelHex(std::string(known.begin(), known.end()))[0].data);
}
