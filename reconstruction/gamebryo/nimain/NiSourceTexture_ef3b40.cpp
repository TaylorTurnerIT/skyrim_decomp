// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xef3b40 CreateSourceTexture
// Adapted bodies: none
#include "NiSourceTexture_ef3b40.h"

NiSourceTexture* CreateSourceTexture(const BSFixedString& a_name)
{
    NiSourceTexture* texture = new NiSourceTexture();
    texture->formatPrefs = g_defaultFormatPrefs;
    texture->flags |= NiSourceTexture::kExternalFlag;
    texture->name.Copy(a_name);
    return texture;
}
