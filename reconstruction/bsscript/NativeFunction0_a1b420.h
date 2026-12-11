// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h).
// Code origin: explicit specialization of the dispatcher wrapper, written from the pinned image listing on the community declarations in NativeFunctionBase.h.
// SPDX-License-Identifier: CC0-1.0
// BGSMusicType: EXE_RTTI; the template argument of the owning class, as its RTTI records them
// DispatchNativeFunction0: GUESS(low) STANDIN; the shared out-of-line helper the wrapper tail-calls
#pragma once

#include "NativeFunction0.h"

class BGSMusicType;

namespace BSScript
{
    // Instantiated in the matching .cpp.
    extern template class NativeFunction0<BGSMusicType, void>;

    namespace Detail
    {
        bool DispatchNativeFunction0(Variable& a_baseValue, NativeFunction0<BGSMusicType, void>::Stub a_stub,
                                     IVirtualMachine& a_vm, std::uint32_t a_stackID, Variable& a_resultValue);
    }
}
