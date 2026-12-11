#include "gtest/gtest.h"
#include <stdint.h>
#include <iostream>
#include <cstring>

extern "C"
{
    #include "kleinlibc/checksum.h"
}

class ChecksumTest : public testing::Test
{
protected:

    void SetUp() override
    {
        
    }
};

/*
Expected CRCs calculated with https://crccalc.com/
*/

TEST(ChecksumTest, CRC16Hex)
{
    uint8_t data[] = {0xDE, 0xAD, 0xBE, 0xEF};
    uint16_t expected_crc = 0x4097;

    uint16_t crc = checksum_crc16_ccitt_false(data, sizeof(data));

    ASSERT_EQ(expected_crc, crc);
}

TEST(ChecksumTest, CRC16String)
{
    char str[] = "Hello, World!";
    uint16_t expected_crc = 0x67DA;

    uint16_t crc = checksum_crc16_ccitt_false((uint8_t*)str, strlen(str)); // Note that strlen does NOT include the NUL terminator

    ASSERT_EQ(expected_crc, crc);
}