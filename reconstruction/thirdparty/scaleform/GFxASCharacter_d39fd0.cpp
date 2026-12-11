// Source exposure: mixed (CrashLogger PDB names and layouts; community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and the CrashLogger layouts; no Scaleform source was used.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xd39fd0 GFxASCharacter::GASObjectInterface_Func8
// Adapted bodies: none
#include "GFxASCharacter_d39fd0.h"

void GFxASCharacter::GASObjectInterface_Func8(void* first, void* second, std::int32_t third, GASObjectInterface*)
{
    GASObject* object = GetBoundScriptObject();
    if (object) {
        object->AddRef();
        GASObjectInterface* target = object;
        target->GASObjectInterface_Func8(first, second, third, this);
        object->Release();
    }
}
