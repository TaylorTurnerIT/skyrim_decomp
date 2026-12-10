// Source exposure: mixed (pinned image and cited community names).
// Code origin: original deleting destructor emitted from the measured allocation size. Stamped as a twin of matched 0xefd6e0 (bsshader/BSParticleShaderGeometry): source copied, names replaced by placeholders.
// Class spelling follows the qualified Address Library names.
// Functionefd6b0, Ownerefd6b0: GUESS(low) STANDIN
#pragma once
#include "../bscore/BSSpinLock.h"
#include <cstdint>

class Ownerefd6b0
{
public:
    Ownerefd6b0();
    virtual ~Ownerefd6b0();
    void* Functionefd6b0();

private:
    std::uint8_t unk08[0x158];      // 08
    void* value160;                 // 160
    BSSpinLock spinLock;            // 168
    std::uint8_t unk170[0x10];      // 170
};
static_assert(sizeof(Ownerefd6b0) == 0x180, "measured allocation size");
