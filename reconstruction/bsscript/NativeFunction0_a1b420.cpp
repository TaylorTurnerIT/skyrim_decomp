// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h).
// Code origin: explicit specialization of the dispatcher wrapper, written from the pinned image listing on the community declarations in NativeFunctionBase.h.
// SPDX-License-Identifier: CC0-1.0
// 0xa1b420 BSScript::NativeFunction0<BGSMusicType, void>::MarshallAndDispatch
// CI hash: 0xa1b420 ?MarshallAndDispatch@?$NativeFunction0@VBGSMusicType@@X@BSScript@@UEBA_NAEAVVariable@2@AEAVIVirtualMachine@2@I0AEBVStackFrame@2@@Z
// Adapted bodies: none.
#include "NativeFunction0_a1b420.h"

namespace BSScript
{
    // Unpacks the receiver and dispatches the registered stub through the shared helper.
    template <>
    bool NativeFunction0<BGSMusicType, void>::MarshallAndDispatch(Variable& a_baseValue, IVirtualMachine& a_vm,
                                                                  std::uint32_t a_stackID, Variable& a_resultValue,
                                                                  const StackFrame& a_frame) const
    {
        const Stack* stack = a_frame.parent;
        stack->GetPageForFrame(&a_frame);
        return Detail::DispatchNativeFunction0(a_baseValue, stub, a_vm, a_stackID, a_resultValue);
    }
}

// Instantiate the class so the specialized dispatcher is emitted for the linker.
template class BSScript::NativeFunction0<BGSMusicType, void>;
