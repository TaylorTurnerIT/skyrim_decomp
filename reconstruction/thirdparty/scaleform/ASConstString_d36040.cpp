// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; no Scaleform source was used.
// SPDX-License-Identifier: CC0-1.0
// 0xd36040 ASConstString::Functiond36040
// Adapted bodies: none known. The origin check reports TestBit as similar to momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (CC0-1.0); that file was not opened while drafting and nothing was adapted from it.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (resembles TestBit, found by the author's similarity scan after drafting; the body was not opened while drafting; nothing was adapted from it; CC0-1.0)
#include "ASConstString_d36040.h"

bool ASConstString::Functiond36040(ASConstString* result)
{
    if (TestBit(node->flagsAndHash, 29)) {
        return true;
    }
    if (!Functiond0a470()) {
        return false;
    }
    if (Functiond0a410(0) != '_') {
        return false;
    }
    GASStringNode* tail;
    Functiond0ac40(&tail);
    if (TestBit(tail->flagsAndHash, 28)) {
        if (result) {
            GASStringNode* const newNode = tail;
            newNode->AddRef();
            result->node->Release();
            result->node = newNode;
        }
        tail->Release();
        return true;
    }
    tail->Release();
    return false;
}
