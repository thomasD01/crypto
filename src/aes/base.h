#pragma once

#include "core.h"
#include <cstdint>
#include <cstddef>
#include <cstdlib>

namespace aes 
{
    namespace base 
    {
        void expand_key(uint8_t *key, uint8_t *&round_keys, const size_t& key_size, size_t& rounds);

        void add_round_key(uint8_t *state, uint8_t* round_key);

        void sub_bytes(uint8_t *state);
        void inverse_sub_bytes(uint8_t *state);

        void shift_rows(uint8_t *state);
        void inverse_shift_rows(uint8_t *state);

        void mix_columns(uint8_t *state);
        void inverse_mix_columns(uint8_t *state);

        template <typename KeyType>
        void encrypt(uint8_t *data, KeyType& key)
        {
            constexpr size_t keySize = sizeof(KeyType) * 8;
            size_t rounds = 0;

            if constexpr (keySize == 128) {
                rounds = 10;
            } else if constexpr (keySize == 192) {
                rounds = 12;
            } else if constexpr (keySize == 256) {
                rounds = 14;
            } else {
                static_assert(keySize == 128 || keySize == 192 || keySize == 256, "Invalid key size");
            }

            uint8_t* round_keys;
            expand_key(reinterpret_cast<uint8_t*>(key), round_keys, keySize, rounds);

            add_round_key(data, round_keys);

            for (size_t i=1; i<rounds; ++i)
            {
                sub_bytes(data);
                shift_rows(data);
                mix_columns(data);
                add_round_key(data, round_keys + i * 16);
            }

            sub_bytes(data);
            shift_rows(data);
            add_round_key(data, round_keys + rounds * 16);
            free(round_keys);
        }

        template <typename KeyType>
        void decrypt(uint8_t *data, KeyType& key)
        {
            constexpr size_t keySize = sizeof(KeyType) * 8;
            size_t rounds = 0;
            if constexpr (keySize == 128) {
                rounds = 10;
            } else if constexpr (keySize == 192) {
                rounds = 12;
            } else if constexpr (keySize == 256) {
                rounds = 14;
            } else {
                static_assert(keySize == 128 || keySize == 192 || keySize == 256, "Invalid key size");
            }

            uint8_t* round_keys;
            expand_key(reinterpret_cast<uint8_t*>(key), round_keys, keySize, rounds);

            add_round_key(data, round_keys + rounds * 16);
            inverse_shift_rows(data);
            inverse_sub_bytes(data);
            for (size_t i = rounds - 1; i > 0; --i)
            {
                add_round_key(data, round_keys + i * 16);
                inverse_mix_columns(data);
                inverse_shift_rows(data);
                inverse_sub_bytes(data);
            }
            add_round_key(data, round_keys);
            free(round_keys);
        }
    }
}
