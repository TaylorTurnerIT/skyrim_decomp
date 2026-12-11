// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction; a one-line helper shared by the world units.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: none
// FlagWord, FlagWord::IsBitSet: GUESS(low); a flag-word bit test by bit index, taking the word by value.
#pragma once

#include <cstdint>

class FlagWord {
public:
    static bool IsBitSet(std::uint32_t a_word, std::uint32_t a_bitIndex)
    {
        return ((a_word >> a_bitIndex) & 1) != 0;
    }
};
