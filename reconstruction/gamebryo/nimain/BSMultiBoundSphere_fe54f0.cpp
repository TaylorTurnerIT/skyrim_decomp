// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0xfe54f0 BSMultiBoundSphere::Functionfe54f0
// Adapted bodies: none.
#include "BSMultiBoundSphere_fe54f0.h"

#include <cmath>

// 2 when the other bound is fully inside this sphere, otherwise whether the two bounds overlap;
// the 0/1/2 return contract is a guess.
int BSMultiBoundSphere::Functionfe54f0(const NiBound& a_bound) const
{
    const float dx = center.x - a_bound.center.x;
    const float dy = center.y - a_bound.center.y;
    const float dz = center.z - a_bound.center.z;
    const float distance = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (distance - (radius - a_bound.radius) <= 0.0f) {
        return 2;
    }
    return distance - (radius + a_bound.radius) <= 0.0f;
}
