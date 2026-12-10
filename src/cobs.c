#include "kleinlibc/cobs.h"

size_t cobs_encode(uint8_t* output, size_t output_length, const uint8_t* input, size_t input_length)
{
    uint8_t* encoded = output;
    uint8_t* code_byte_ptr = encoded++;
    uint8_t code_byte = 1;

    for (size_t i = 0; i < input_length; i++)
    {
        if (input[i] != 0)
        {
            *encoded++ = input[i];
            code_byte++;
        }
        
        if (input[i] == 0 || code_byte == 0xFF)
        {
            *code_byte_ptr = code_byte;
            code_byte = 1;
            code_byte_ptr = encoded++;
        }
    }

    // Write last code byte
    *code_byte_ptr = code_byte;

    // Write zero delimiter
    *encoded++ = 0;

    return (encoded - output);
}

size_t cobs_decode(uint8_t* output, size_t output_length, const uint8_t* input, size_t input_length)
{
    uint8_t code_byte = input[0];
    size_t output_index = 0;
    size_t block_size = 0;

    for (size_t i = 1; i < input_length; i++)
    {
        if (input[i] == 0)
        {
            // Done
            return output_index;
        }
        
        block_size++;

        if (block_size == code_byte)
        {
            block_size = 0;
            
            if (code_byte != 0xFF)
            {
                output[output_index++] = 0;
            }
            
            code_byte = input[i];
        }
        else
        {
            output[output_index++] = input[i];
        }
    }

    return 0;
}
