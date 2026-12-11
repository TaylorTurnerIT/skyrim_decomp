// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiSpotLight, NiSpotLight::SaveBinary: CRASHLOGGER_PDB(59818@2026.10.24)
// m_kWorldDir, m_fOuterSpotAngle, m_fInnerSpotAngle, m_fSpotExponent: SYMBOLS(fo4-pdb)
// WriteFloat: GUESS(low)
#pragma once

#include <cstddef>

#include "NiPointLight.h"

// Writes one float to a binary stream and advances the stream position.
inline void WriteFloat(NiBinaryStream* a_output, const float& a_value)
{
    std::uint32_t size = sizeof(a_value);
    a_output->_absoluteCurrentPos += a_output->_writeFn(a_output, &a_value, size, &size, 1);
}

class NiSpotLight : public NiPointLight
{
public:
    void SaveBinary(NiStream& a_stream) override;  // compared: 0xf162a0

    float m_kWorldDir[3];     // 150
    float m_fOuterSpotAngle;  // 15C
    float m_fInnerSpotAngle;  // 160
    float m_fSpotExponent;    // 164
};
static_assert(offsetof(NiSpotLight, m_fOuterSpotAngle) == 0x15C, "outer angle offset");
static_assert(offsetof(NiSpotLight, m_fInnerSpotAngle) == 0x160, "inner angle offset");
static_assert(offsetof(NiSpotLight, m_fSpotExponent) == 0x164, "exponent offset");
