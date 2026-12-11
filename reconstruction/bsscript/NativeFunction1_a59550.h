// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h).
// Code origin: explicit instantiation of the dispatcher template, written from the pinned image listing on the community declarations in NativeFunctionBase.h.
// SPDX-License-Identifier: CC0-1.0
// BGSKeyword, TESObjectREFR: EXE_RTTI; the template arguments of the owning class, as its RTTI records them
// PackObject: GUESS(low)
#pragma once

#include "NativeFunction1.h"

class BGSKeyword;
class TESObjectREFR;

namespace BSScript
{
    inline Variable PackObject(bool a_src, IVirtualMachine&)
    {
        TypeInfo type(TypeInfo::kBool);
        Variable result(type);
        result.value = a_src ? 1u : 0u;
        return result;
    }

    // Instantiated in the matching .cpp.
    extern template class NativeFunction1<TESObjectREFR, bool, BGSKeyword*>;
}
