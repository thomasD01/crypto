#include <iostream>
#include <cstdint>
#include <cstdlib>
#include "aes/base.h"

int main(int argc, char** argv)
{
    std::cout << "Hello, World!" << std::endl;

    uint8_t key[] = {
        0x00, 0x01, 0x02, 0x03,
        0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b,
        0x0c, 0x0d, 0x0e, 0x0f,
        0x10, 0x11, 0x12, 0x13,
        0x14, 0x15, 0x16, 0x17
    };
    uint8_t data[] = { 
        0x00, 0x11, 0x22, 0x33,
        0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb,
        0xcc, 0xdd, 0xee, 0xff
    };

    aes::base::encrypt(data, key);

    for (size_t i = 0; i < 16; ++i)
    {
        std::cout << std::hex << static_cast<int>(data[i]) << " ";
    }
    std::cout << std::endl;

    aes::base::decrypt(data, key);

    for (size_t i = 0; i < 16; ++i)
    {
        std::cout << std::hex << static_cast<int>(data[i]) << " ";
    }
    std::cout << std::endl;

    return EXIT_SUCCESS;
}