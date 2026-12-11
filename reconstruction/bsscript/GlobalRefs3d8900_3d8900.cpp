// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x3d8900 GlobalRefs3d8900::Function3d8900
// Adapted bodies: none known. The header's HandledRef3d8900::DecRefCount follows, same shape, CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/B/BSHandleRefObject.cpp:12 (MIT); that body was not opened.
#include "GlobalRefs3d8900_3d8900.h"

void GlobalRefs3d8900::Function3d8900()
{
    if (g_flag31e05a0) {
        g_flag31e05a0 = nullptr;
        Function3df5c0(&g_handle31e05b4);
        g_handle31e05b4 = g_invalidHandle219e55c;
    }
    if (g_ref31e0778) {
        {
            RefHandle3d8900 handle;
            FreeHandle1c7bb0(MakeHandle2f60c0(g_ref31e0778, &handle));
        }
        if (g_ref31e0778) {
            RefOwner3d8900* ref = g_ref31e0778;
            g_ref31e0778 = nullptr;
            ref->refBase.DecRefCount();
        }
    }
}
