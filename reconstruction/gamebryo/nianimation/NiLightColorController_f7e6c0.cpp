// Source exposure: mixed (CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from pinned-image observations.
// 0xf7e6c0 NiLightColorController::IsEqual
// Adapted bodies: none
#include "NiLightColorController_f7e6c0.h"

// Compares base controller state and the ambient-channel flag bit against another object.
bool NiLightColorController::IsEqual(NiObject* a_object)
{
    if (!NiPoint3InterpController::IsEqual(a_object)) {
        return false;
    }

    NiLightColorController* other = static_cast<NiLightColorController*>(a_object);
    if (other->GetAmbient() != GetAmbient()) {
        return false;
    }

    return true;
}
