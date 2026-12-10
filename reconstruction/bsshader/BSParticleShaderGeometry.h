// Source exposure: mixed (pinned image and cited community names).
// 0xefd6e0 BSParticleShaderGeometry::Functionefd6e0
// 0x26d310 BSParticleShaderGeometry::~BSParticleShaderGeometry
// Code origin: original deleting destructor emitted from the measured allocation size.
// BSParticleShaderGeometry: GUESS(low)
// Class spelling follows the qualified Address Library names.
// BSParticleShaderGeometry::~BSParticleShaderGeometry: COMMUNITY(meh321/AddressLibraryDatabase@0379cb6, permission)
#pragma once

#include "../bscore/BSSpinLock.h"
#include <cstdint>

// value160, spinLock: GUESS(low)
class BSParticleShaderGeometry
{
public:
    BSParticleShaderGeometry();
    virtual ~BSParticleShaderGeometry();
    void* Functionefd6e0();

private:
    std::uint8_t unk08[0x158];      // 08
    void* value160;                 // 160
    BSSpinLock spinLock;            // 168
    std::uint8_t unk170[0x10];      // 170
};
static_assert(sizeof(BSParticleShaderGeometry) == 0x180, "measured allocation size");
