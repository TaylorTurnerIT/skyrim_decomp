// Source exposure: mixed (community headers; sibling symbol-file names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1e60b0 SetInitialized
// CI hash: 0x1e60b0 ?SetInitialized@@YAXPEAVTESForm@@_N@Z
// Adapted bodies: none
#include "FreeFunction_1e60b0.h"

// Sets or clears the record flag that marks the form as initialised.
void SetInitialized(TESForm* a_form, bool a_set)
{
    if (a_set) {
        a_form->formFlags |= kInitialized;
    } else {
        a_form->formFlags &= ~kInitialized;
    }
}
