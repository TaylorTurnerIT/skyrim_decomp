// Source exposure: mixed (community headers; the pinned image listing).
// Code origin: original body from the pinned image listing; declarations are stand-in guesses.
// SPDX-License-Identifier: CC0-1.0
// 0xefd6e0 BSParticleShaderGeometry::Functionefd6e0
// 0x26d310 BSParticleShaderGeometry::~BSParticleShaderGeometry
// Adapted bodies: none for Functionefd6e0.
// Source exposure: mixed (pinned image and cited community names).
// Code origin: original deleting destructor emitted from the measured allocation size.
// Adapted bodies: none
#include "BSParticleShaderGeometry.h"

// Emit the virtual deleting destructor with the class constructor.
// The constructor is not a compared function and no retail address is claimed for it.
BSParticleShaderGeometry::BSParticleShaderGeometry() = default;

// Body from the pinned image listing; names are stand-ins.
// 0xefd6e0 BSParticleShaderGeometry::Functionefd6e0
// Adapted bodies: none
void* BSParticleShaderGeometry::Functionefd6e0()
{
    spinLock.Lock(0);
    return value160;
}
