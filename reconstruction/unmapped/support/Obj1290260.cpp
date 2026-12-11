// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1290260 Obj1290260::Text1290260
// CI hash: 0x1290260 ?Text1290260@Obj1290260@@QEBAPEBDXZ
// Adapted bodies: none.
#include "Obj1290260.h"

// The target's text, or an empty string when the target is gone.
const char* Obj1290260::Text1290260() const
{
    std::shared_ptr<Target1290260> target = LockTarget1290260(*this);
    if (!target) {
        return EmptyText1b58020::text;
    }
    return target->Text1290260();
}
