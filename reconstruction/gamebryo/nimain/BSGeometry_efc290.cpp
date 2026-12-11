// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0xefc290 BSGeometry::LinkObject
// Adapted bodies: none
#include "BSGeometry_efc290.h"

// Resolve linked skin, shader property, and alpha property objects from the loading stream.
void BSGeometry::LinkObject(NiStream& a_stream)
{
    NiAVObject::LinkObject(a_stream);
    skinInstance = reinterpret_cast<NiSkinInstance*>(a_stream.GetObjectFromLinkID());
    BSShaderProperty* shader = reinterpret_cast<BSShaderProperty*>(a_stream.GetObjectFromLinkID());
    if (shader) {
        shader->SetupGeometry(this);
    }
    shaderProperty = shader;
    AttachProperty(reinterpret_cast<NiAlphaProperty*>(a_stream.GetObjectFromLinkID()));
}
