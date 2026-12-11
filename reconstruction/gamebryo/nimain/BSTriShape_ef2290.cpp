// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xef2290 BSTriShape::~BSTriShape
// Adapted bodies: none
#include "BSTriShape_ef2290.h"

// Release renderer tri-shape data before destroying the base BSGeometry.
BSTriShape::~BSTriShape()
{
    if (rendererData) {
        g_renderer->DestroyTriShape(rendererData);
        rendererData = nullptr;
    }
}
