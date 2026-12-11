// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf162a0 NiSpotLight::SaveBinary
// Adapted bodies: none
#include "NiSpotLight_f162a0.h"

// Saves the base point light and the three spotlight angle and exponent scalars.
void NiSpotLight::SaveBinary(NiStream& a_stream)
{
    NiPointLight::SaveBinary(a_stream);
    WriteFloat(a_stream.oStr, m_fOuterSpotAngle);
    WriteFloat(a_stream.oStr, m_fInnerSpotAngle);
    WriteFloat(a_stream.oStr, m_fSpotExponent);
}
