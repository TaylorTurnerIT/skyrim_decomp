// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xee1250 NiAVObject::dtor_deleting
// CI hash: 0xee1250 ??_GNiAVObject@@UEAAPEAXI@Z
// Adapted bodies: none known. The slot's operator= and Drop follows, same shape, CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiSmartPointer.h:78 (NiPointer::operator=), src/RE/N/NiRefObject.cpp:28 (NiRefObject::DecRefCount), src/RE/N/NiRefObject.cpp:22 (NiRefObject::IncRefCount) (MIT); those bodies were not opened.
#include "NiAVObject_ee1250.h"

// The compared scalar deleting destructor (0xee1250) is generated from this definition, which it
// inlines. The standalone copy of this destructor is not compared or claimed in this unit.
NiAVObject::~NiAVObject()
{
    if (collisionObject) {
        collisionObject->Unk_25(nullptr);
    }
    collisionObject = nullptr;
}
