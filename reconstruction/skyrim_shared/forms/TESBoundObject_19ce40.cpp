// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none
// 0x19ce40 TESBoundObject::Function19ce40
// CI hash: 0x19ce40 ?Function19ce40@TESBoundObject@@QEAAPEAXPEAVTESObjectREFR@@@Z
#include "TESBoundObject_19ce40.h"

void* TESBoundObject::Function19ce40(TESObjectREFR* a_ref)
{
    if (a_ref && a_ref->baseObj == this) {
        return a_ref->Function2eebe0();
    }

    void* result = dynamic_cast<TESModel*>(this);
    if (!result) {
        if (auto* biped = dynamic_cast<TESBipedModelForm*>(this)) {
            std::uint32_t sex = 0;
            if (a_ref) {
                if (auto* owner = a_ref->GetOwner()) {
                    if (owner->formType == FormType::NPC) {
                        sex = static_cast<TESNPC*>(owner)->Function3afeb0();
                    }
                }
            }
            result = biped->Function1df8d0(sex);
        }
    }

    return result;
}
