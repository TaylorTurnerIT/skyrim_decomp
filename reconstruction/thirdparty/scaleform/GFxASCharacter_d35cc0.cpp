// Source exposure: mixed (CrashLogger PDB names and layouts; community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and the CrashLogger layouts; no Scaleform source was used.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xd35cc0 GFxASCharacter::GASObjectInterface_Func18
// Adapted bodies: none
#include "GFxASCharacter_d35cc0.h"

bool GFxASCharacter::GASObjectInterface_Func18(void* first, void* second, bool flag)
{
    GASObject* object = GetBoundScriptObject();
    if (object) {
        object->AddRef();
        GASObjectInterface* target = object;
        const bool result = target->GASObjectInterface_Func18(first, second, flag);
        object->Release();
        return result;
    }
    return false;
}
