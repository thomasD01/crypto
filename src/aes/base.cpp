#include "base.h"

using namespace aes::core;

void aes::base::expand_key(uint8_t *key, uint8_t *&round_keys, const size_t& key_size, size_t& rounds)
{
    round_keys = (uint8_t*)malloc(128 * (rounds + 1));
    auto N = key_size / 32;

    for (size_t i = 0; i < N; ++i) 
    {
        unpack(pack(key + i*4), round_keys + i*4);
    }
    for (size_t i = N; i < 4 * (rounds + 1); ++i) 
    {
        if (i % N == 0)
        {
            unpack(pack(round_keys + (i-N)*4) ^ forward_sbox(ROTL(pack(round_keys + (i-1) * 4), 8)) ^ rcon(i / N), round_keys + i*4);
            continue;
        }
        if (N > 6 && i % N == 4) 
        {
            unpack(pack(round_keys + (i-N)*4) ^ forward_sbox(pack(round_keys + (i-1)*4)), round_keys + i*4);
            continue;
        }
        unpack(pack(round_keys + (i-N)*4) ^ pack(round_keys + (i-1)*4), round_keys + i*4);
    }
}

void aes::base::add_round_key(uint8_t *state, uint8_t* round_key)
{
    for (size_t i = 0; i < 16; ++i)
    {
        state[i] ^= round_key[i];
    }
}

void aes::base::sub_bytes(uint8_t *state)
{
    for (size_t i = 0; i < 16; ++i)
    {
        state[i] = forward_sbox(state[i]);
    }
}

void aes::base::inverse_sub_bytes(uint8_t *state)
{
    for (size_t i = 0; i < 16; ++i)
    {
        state[i] = inverse_sbox(state[i]);
    }
}

void aes::base::shift_rows(uint8_t *state)
{
    uint8_t temp[4];

    // Row 1 skip
    // Row 2
    temp[0] = state[1];
    temp[1] = state[5];
    temp[2] = state[9];
    temp[3] = state[13];

    state[1] = temp[1];
    state[5] = temp[2];
    state[9] = temp[3];
    state[13] = temp[0];

    // Row 3
    temp[0] = state[2];
    temp[1] = state[6];
    temp[2] = state[10];
    temp[3] = state[14];

    state[2] = temp[2];
    state[6] = temp[3];
    state[10] = temp[0];
    state[14] = temp[1];

    // Row 4
    temp[0] = state[3];
    temp[1] = state[7];
    temp[2] = state[11];
    temp[3] = state[15];
    state[3] = temp[3];
    state[7] = temp[0];
    state[11] = temp[1];
    state[15] = temp[2];
}

void aes::base::inverse_shift_rows(uint8_t *state)
{
    uint8_t temp[4];

    // Row 1 skip
    // Row 2
    temp[0] = state[13];
    temp[1] = state[1];
    temp[2] = state[5];
    temp[3] = state[9];

    state[1] = temp[0];
    state[5] = temp[1];
    state[9] = temp[2];
    state[13] = temp[3];

    // Row 3
    temp[0] = state[10];
    temp[1] = state[14];
    temp[2] = state[2];
    temp[3] = state[6];

    state[2] = temp[0];
    state[6] = temp[1];
    state[10] = temp[2];
    state[14] = temp[3];

    // Row 4
    temp[0] = state[7];
    temp[1] = state[11];
    temp[2] = state[15];
    temp[3] = state[3];

    state[3] = temp[0];
    state[7] = temp[1];
    state[11] = temp[2];
    state[15] = temp[3];
}

void aes::base::mix_columns(uint8_t *state)
{
    uint8_t temp[16];
    for (size_t i = 0; i < 16; ++i)
    {
        temp[i] = state[i];
    }

    for (size_t i = 0; i < 4; ++i)
    {
        state[i*4 + 0] = gmul2(temp[i*4 + 0]) ^ gmul3(temp[i*4 + 1]) ^ temp[i*4 + 2] ^ temp[i*4 + 3];
        state[i*4 + 1] = temp[i*4 + 0] ^ gmul2(temp[i*4 + 1]) ^ gmul3(temp[i*4 + 2]) ^ temp[i*4 + 3];
        state[i*4 + 2] = temp[i*4 + 0] ^ temp[i*4 + 1] ^ gmul2(temp[i*4 + 2]) ^ gmul3(temp[i*4 + 3]);
        state[i*4 + 3] = gmul3(temp[i*4 + 0]) ^ temp[i*4 + 1] ^ temp[i*4 + 2] ^ gmul2(temp[i*4 + 3]);
    }
}

void aes::base::inverse_mix_columns(uint8_t *state)
{
    uint8_t temp[16];
    for (size_t i = 0; i < 16; ++i)
    {
        temp[i] = state[i];
    }

    for (size_t i = 0; i < 4; ++i)
    {
        state[i*4+0] = gmul14(temp[i*4 + 0]) ^ gmul11(temp[i*4 + 1]) ^ gmul13(temp[i*4 + 2]) ^ gmul9(temp[i*4 + 3]);
        state[i*4+1] = gmul9(temp[i*4 + 0]) ^ gmul14(temp[i*4 + 1]) ^ gmul11(temp[i*4 + 2]) ^ gmul13(temp[i*4 + 3]);
        state[i*4+2] = gmul13(temp[i*4 + 0]) ^ gmul9(temp[i*4 + 1]) ^ gmul14(temp[i*4 + 2]) ^ gmul11(temp[i*4 + 3]);
        state[i*4+3] = gmul11(temp[i*4 + 0]) ^ gmul13(temp[i*4 + 1]) ^ gmul9(temp[i*4 + 2]) ^ gmul14(temp[i*4 + 3]);
    }
}
