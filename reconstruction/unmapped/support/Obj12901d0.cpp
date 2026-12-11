// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x12901d0 Obj12901d0::Text12901d0
// CI hash: 0x12901d0 ?Text12901d0@Obj12901d0@@QEBAPEBDXZ
// Adapted bodies: none.
#include "Obj12901d0.h"

// The target's text, or an empty string when the target is gone.
const char* Obj12901d0::Text12901d0() const
{
    std::shared_ptr<Target12901d0> target = LockTarget12901d0(*this);
    if (!target) {
        return EmptyText1b58020::text;
    }
    return target->Text12901d0();
}
