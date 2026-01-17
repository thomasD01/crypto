#pragma once

#include <cstdint>
#include <cstddef>

namespace aes
{
    namespace core
    {
        extern const uint8_t sbox[256];
        extern const uint8_t inv_sbox[256];
        extern const uint8_t rc[11];

        inline uint8_t forward_sbox(uint8_t x)
        {
            return sbox[x];
        }
        inline uint32_t forward_sbox(uint32_t x)
        {
            return (sbox[(x >> 24) & 0xFF] << 24) |
                   (sbox[(x >> 16) & 0xFF] << 16) |
                   (sbox[(x >> 8) & 0xFF] << 8) |
                   (sbox[x & 0xFF]);
        }
        inline uint8_t inverse_sbox(uint8_t x)
        {
            return inv_sbox[x];
        }
        inline uint32_t inverse_sbox(uint32_t x)
        {
            return (inv_sbox[(x >> 24) & 0xFF] << 24) |
                   (inv_sbox[(x >> 16) & 0xFF] << 16) |
                   (inv_sbox[(x >> 8) & 0xFF] << 8) |
                   (inv_sbox[x & 0xFF]);
        }

        inline uint32_t rcon(size_t i)
        {
            return (uint32_t)rc[i] << 24;
        }

        inline uint32_t pack(uint8_t* bytes)
        {
            return (uint32_t(bytes[0]) << 24) |
                   (uint32_t(bytes[1]) << 16) |
                   (uint32_t(bytes[2]) << 8)  |
                   (uint32_t(bytes[3]));
        }
        inline void unpack(uint32_t word, uint8_t* bytes)
        {
            bytes[0] = (word >> 24) & 0xFF;
            bytes[1] = (word >> 16) & 0xFF;
            bytes[2] = (word >> 8) & 0xFF;
            bytes[3] = word & 0xFF;
        }

        inline uint8_t gmul2(uint8_t state)
        {
            if (state & 0x80)
            {
                return (state << 1) ^ 0x1b;
            }
            else
            {
                return state << 1;
            }
        }
        inline uint8_t gmul3(uint8_t state)
        {
            return gmul2(state) ^ state;
        }
        inline uint8_t gmul4(uint8_t state)
        {
            return gmul2(gmul2(state));
        }
        inline uint8_t gmul8(uint8_t state)
        {
            return gmul2(gmul2(gmul2(state)));
        }
        inline uint8_t gmul9(uint8_t state)
        {
            return gmul2(gmul2(gmul2(state))) ^ state;
        }
        inline uint8_t gmul11(uint8_t state)
        {
            return gmul2(gmul2(gmul2(state)) ^ state) ^ state;
        }
        inline uint8_t gmul13(uint8_t state)
        {
            return gmul2(gmul2(gmul2(state) ^ state)) ^ state;
        }
        inline uint8_t gmul14(uint8_t state)
        {
            return gmul2(gmul2(gmul2(state) ^ state) ^ state);
        }

        template <typename T>
        T ROTL(T x, size_t shift)
        {
            return (x << shift) | (x >> (sizeof(T) - shift));
        }

        template <typename T>
        T ROTR(T x, size_t shift)
        {
            return (x >> shift) | (x << (sizeof(T) - shift));
        }
    }
}