// Source exposure: mixed (community headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1061340 NiAVObject::Visit1061340
// Adapted bodies: none
#include "NiAVObject_1061340.h"

WalkResult1061340 NiAVObject::Visit1061340(NiAVObject* object, SceneVisitor1061340& visitor)
{
    WalkResult1061340 result = WalkResult1061340::kContinue;
    if (object) {
        result = visitor(object);
        if (result == WalkResult1061340::kSkipChildren) {
            result = WalkResult1061340::kContinue;
        } else {
            NiNode* node = object->AsNode();
            if (node) {
                const std::uint32_t count = node->children._freeIdx;
                for (std::uint32_t i = 0; i < count; ++i) {
                    if (result == WalkResult1061340::kStop) {
                        break;
                    }
                    result = Visit1061340(node->children._data[i].get(), visitor);
                }
            }
        }
    }
    return result;
}
