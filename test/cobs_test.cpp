#include "gtest/gtest.h"
#include <stdint.h>
#include <iostream>

extern "C"
{
    #include "kleinlibc/cobs.h"
}

class CobsTest : public testing::Test
{
protected:

    void SetUp() override
    {
        
    }
};

TEST(CobsTest, EncodeSingleZero)
{
    uint8_t buffer[] = {0x00};
    uint8_t expected[] = {0x01, 0x01, 0x00};

    constexpr size_t INPUT_BUFFER_SIZE = sizeof(buffer)/sizeof(buffer[0]);
    constexpr size_t OUTPUT_BUFFER_SIZE = sizeof(expected)/sizeof(expected[0]);

    uint8_t encoded[OUTPUT_BUFFER_SIZE];
    cobs_encode(encoded, OUTPUT_BUFFER_SIZE, buffer, INPUT_BUFFER_SIZE);

    for (size_t i = 0; i < OUTPUT_BUFFER_SIZE; i++)
    {
        ASSERT_EQ(expected[i], encoded[i]);
    }
}

TEST(CobsTest, EncodeSingleNonZero)
{
    uint8_t buffer[] = {0x01};
    uint8_t expected[] = {0x02, 0x01, 0x00};

    constexpr size_t INPUT_BUFFER_SIZE = sizeof(buffer)/sizeof(buffer[0]);
    constexpr size_t OUTPUT_BUFFER_SIZE = sizeof(expected)/sizeof(expected[0]);

    uint8_t encoded[OUTPUT_BUFFER_SIZE];
    size_t output_size = cobs_encode(encoded, OUTPUT_BUFFER_SIZE, buffer, INPUT_BUFFER_SIZE);

    ASSERT_EQ(OUTPUT_BUFFER_SIZE, output_size);

    for (size_t i = 0; i < OUTPUT_BUFFER_SIZE; i++)
    {
        ASSERT_EQ(expected[i], encoded[i]);
    }
}

TEST(CobsTest, EncodeMultipleZeroes)
{
    uint8_t buffer[] = {0x00, 0x00};
    uint8_t expected[] = {0x01, 0x01, 0x01, 0x00};

    constexpr size_t INPUT_BUFFER_SIZE = sizeof(buffer)/sizeof(buffer[0]);
    constexpr size_t OUTPUT_BUFFER_SIZE = sizeof(expected)/sizeof(expected[0]);

    uint8_t encoded[OUTPUT_BUFFER_SIZE];
    size_t output_size = cobs_encode(encoded, OUTPUT_BUFFER_SIZE, buffer, INPUT_BUFFER_SIZE);

    ASSERT_EQ(OUTPUT_BUFFER_SIZE, output_size);

    for (size_t i = 0; i < OUTPUT_BUFFER_SIZE; i++)
    {
        ASSERT_EQ(expected[i], encoded[i]);
    }
}

TEST(CobsTest, EncodeMultipleNonZeroes)
{
    uint8_t buffer[] = {0x01, 0x02, 0x03, 0x04, 0x05};
    uint8_t expected[] = {0x06, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00};

    constexpr size_t INPUT_BUFFER_SIZE = sizeof(buffer)/sizeof(buffer[0]);
    constexpr size_t OUTPUT_BUFFER_SIZE = sizeof(expected)/sizeof(expected[0]);

    uint8_t encoded[OUTPUT_BUFFER_SIZE];
    size_t output_size = cobs_encode(encoded, OUTPUT_BUFFER_SIZE, buffer, INPUT_BUFFER_SIZE);

    ASSERT_EQ(OUTPUT_BUFFER_SIZE, output_size);

    for (size_t i = 0; i < OUTPUT_BUFFER_SIZE; i++)
    {
        ASSERT_EQ(expected[i], encoded[i]);
    }
}

TEST(CobsTest, EncodeMixed)
{
    uint8_t buffer[] = {0x01, 0x02, 0x03, 0x00, 0x05};
    uint8_t expected[] = {0x04, 0x01, 0x02, 0x03, 0x02, 0x05, 0x00};

    constexpr size_t INPUT_BUFFER_SIZE = sizeof(buffer)/sizeof(buffer[0]);
    constexpr size_t OUTPUT_BUFFER_SIZE = sizeof(expected)/sizeof(expected[0]);

    uint8_t encoded[OUTPUT_BUFFER_SIZE];
    size_t output_size = cobs_encode(encoded, OUTPUT_BUFFER_SIZE, buffer, INPUT_BUFFER_SIZE);

    ASSERT_EQ(OUTPUT_BUFFER_SIZE, output_size);

    for (size_t i = 0; i < OUTPUT_BUFFER_SIZE; i++)
    {
        ASSERT_EQ(expected[i], encoded[i]);
    }
}

TEST(CobsTest, EncodeLongFrame)
{
    constexpr size_t INPUT_BUFFER_SIZE = 300;
    constexpr size_t OUTPUT_BUFFER_SIZE = 300 + 3; // start byte, skip byte, delimiter

    uint8_t buffer[INPUT_BUFFER_SIZE];
    memset(buffer, 0x01, INPUT_BUFFER_SIZE);
    uint8_t expected[OUTPUT_BUFFER_SIZE];
    memset(expected, 0x01, OUTPUT_BUFFER_SIZE);
    expected[0] = 0xFF;
    expected[255] = 47;
    expected[OUTPUT_BUFFER_SIZE - 1] = 0x00;

    uint8_t encoded[OUTPUT_BUFFER_SIZE];
    size_t output_size = cobs_encode(encoded, OUTPUT_BUFFER_SIZE, buffer, INPUT_BUFFER_SIZE);

    ASSERT_EQ(OUTPUT_BUFFER_SIZE, output_size);

    for (size_t i = 0; i < OUTPUT_BUFFER_SIZE; i++)
    {
        ASSERT_EQ(expected[i], encoded[i]);
    }
}

TEST(CobsTest, DecodeSingleZero)
{
    constexpr size_t BUFFER_SIZE = 3;

    uint8_t encoded[BUFFER_SIZE] = {0x01, 0x01, 0x00};
    uint8_t expected[1] = {0x00};
    
    uint8_t decoded[BUFFER_SIZE];

    const size_t decoded_size = cobs_decode(decoded, BUFFER_SIZE, encoded, BUFFER_SIZE);

    ASSERT_EQ(1, decoded_size);

    for (size_t i = 0; i < decoded_size; i++)
    {
        ASSERT_EQ(expected[i], decoded[i]);
    }
}

TEST(CobsTest, DecodeSingleNonZero)
{
    constexpr size_t BUFFER_SIZE = 3;

    uint8_t encoded[BUFFER_SIZE] = {0x02, 0x01, 0x00};
    uint8_t expected[1] = {0x01};
    
    uint8_t decoded[BUFFER_SIZE];

    const size_t decoded_size = cobs_decode(decoded, BUFFER_SIZE, encoded, BUFFER_SIZE);

    ASSERT_EQ(1, decoded_size);

    for (size_t i = 0; i < decoded_size; i++)
    {
        ASSERT_EQ(expected[i], decoded[i]);
    }
}

TEST(CobsTest, DecodeMixedFrame)
{
    constexpr size_t BUFFER_SIZE = 7;

    uint8_t encoded[BUFFER_SIZE] = {0x04, 0x01, 0x02, 0x03, 0x02, 0x05, 0x00};
    uint8_t expected[5] = {0x01, 0x02, 0x03, 0x00, 0x05};
    
    uint8_t decoded[BUFFER_SIZE];

    const size_t decoded_size = cobs_decode(decoded, BUFFER_SIZE, encoded, BUFFER_SIZE);

    ASSERT_EQ(5, decoded_size);

    for (size_t i = 0; i < decoded_size; i++)
    {
        ASSERT_EQ(expected[i], decoded[i]);
    }
}

TEST(CobsTest, DecodeLongFrame)
{
    constexpr size_t BUFFER_SIZE = 300 + 3;
    constexpr size_t EXPECTED_OUTPUT_LENGTH = 300; // start byte, skip byte, delimiter

    uint8_t encoded[BUFFER_SIZE];
    memset(encoded, 0x01, BUFFER_SIZE);
    encoded[0] = 0xFF;
    encoded[255] = 47;
    encoded[BUFFER_SIZE - 1] = 0x00;

    uint8_t expected[BUFFER_SIZE];
    memset(expected, 0x01, BUFFER_SIZE);

    uint8_t decoded[BUFFER_SIZE];

    size_t output_size = cobs_decode(decoded, BUFFER_SIZE, encoded, BUFFER_SIZE);

    ASSERT_EQ(EXPECTED_OUTPUT_LENGTH, output_size);

    for (size_t i = 0; i < output_size; i++)
    {
        ASSERT_EQ(expected[i], decoded[i]);
    }
}

TEST(CobsTest, SameDataAfterEncodeAndDecode)
{
    constexpr size_t BUFFER_SIZE = 2048;
    constexpr size_t MAX_OUTPUT_SIZE = COBS_MAX_OUTPUT_LENGTH(BUFFER_SIZE);
    uint8_t original[BUFFER_SIZE];

    for (size_t i = 0; i < BUFFER_SIZE; i++)
    {
        original[i] = i*7;
    }
    
    uint8_t encoded[MAX_OUTPUT_SIZE];
    uint8_t decoded[BUFFER_SIZE];

    size_t encoded_size = cobs_encode(encoded, MAX_OUTPUT_SIZE, original, BUFFER_SIZE);
    size_t decoded_size = cobs_decode(decoded, BUFFER_SIZE, encoded, encoded_size);

    ASSERT_EQ(BUFFER_SIZE, decoded_size);

    for (size_t i = 0; i < decoded_size; i++)
    {
        ASSERT_EQ(original[i], decoded[i]);
    }
}
