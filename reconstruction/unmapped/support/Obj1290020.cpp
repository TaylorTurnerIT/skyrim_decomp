// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1290020 Obj1290020::Text1290020
// CI hash: 0x1290020 ?Text1290020@Obj1290020@@QEBAPEBDXZ
// Adapted bodies: none.
#include "Obj1290020.h"

// The target's text, or an empty string when the target is gone.
const char* Obj1290020::Text1290020() const
{
    std::shared_ptr<Target1290020> target = LockTarget1290020(*this);
    if (!target) {
        return EmptyText1b58020::text;
    }
    return target->Text1290020();
}
