// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x12902f0 Obj12902f0::Text12902f0
// CI hash: 0x12902f0 ?Text12902f0@Obj12902f0@@QEBAPEBDXZ
// Adapted bodies: none.
#include "Obj12902f0.h"

// The target's text, or an empty string when the target is gone.
const char* Obj12902f0::Text12902f0() const
{
    std::shared_ptr<Target12902f0> target = LockTarget12902f0(*this);
    if (!target) {
        return EmptyText1b58020::text;
    }
    return target->Text12902f0();
}
