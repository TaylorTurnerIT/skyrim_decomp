// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x116f4f0 BSScaleformExternalTexture::SetTexture
// Adapted bodies: none
#include "BSScaleformExternalTexture_116f4f0.h"

// Replace the external texture reference and notify the Scaleform loader when non-null.
void BSScaleformExternalTexture::SetTexture(NiTexture* a_texture)
{
    if (gamebryoTexture == a_texture) {
        return;
    }

    ReleaseTexture();

    NiTexture* previous = gamebryoTexture;
    if (previous != a_texture) {
        if (a_texture) {
            a_texture->IncRefCount();
        }
        gamebryoTexture = a_texture;
        if (previous) {
            previous->DecRefCount();
        }
    }

    if (gamebryoTexture) {
        g_scaleformManager->loader->SetTexture(this);
    }
}
