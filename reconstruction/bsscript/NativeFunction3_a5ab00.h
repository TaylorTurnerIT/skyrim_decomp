// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h and IVirtualMachine.h).
// Code origin: reconstruction written from the pinned image listing, on the community declarations in NativeFunctionBase.h and IVirtualMachine.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NativeFunction3, TESObjectREFR, Actor, TESNPC, BGSEncounterZone: EXE_RTTI
// NativeFunctionBase::MarshallAndDispatch, FORMTYPE: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BGSEncounterZone: EXE_RTTI STANDIN; partial declaration with only the form type constant UnpackObject reads
// Stub, stub, UnpackArgument: GUESS(low)
#pragma once

#include "IVirtualMachine.h"

class Actor;
class TESNPC;
class TESObjectREFR;

class BGSEncounterZone
{
public:
    static constexpr VMTypeID FORMTYPE = 0x67;
};

namespace BSScript
{
    extern template TESNPC* UnpackArgument<TESNPC*>(const StackFrame& a_frame, std::uint32_t a_index,
        std::uint32_t a_page, IVirtualMachine& a_vm);
    extern template TESObjectREFR* UnpackObject<TESObjectREFR>(Variable& a_value, IVirtualMachine& a_vm);
    extern template Variable PackObject<Actor>(Actor* a_src, IVirtualMachine& a_vm);

    template <>
    inline std::uint32_t UnpackArgument<std::uint32_t>(const StackFrame& a_frame, std::uint32_t a_index,
        std::uint32_t a_page, IVirtualMachine&)
    {
        if (a_index < a_frame.size) {
            Variable& var = a_frame.parent->GetStackFrameVariable(&a_frame, a_index, a_page);
            std::int32_t value = (var.type.GetUnmangledRawType() == TypeInfo::kInt)
                ? static_cast<std::int32_t>(var.value)
                : 0;
            return value >= 0 ? static_cast<std::uint32_t>(value) : 0u;
        }
        return 0u;
    }

    template <class Base, class R, class A0, class A1, class A2>
    class NativeFunction3 : public NativeFunctionBase
    {
    public:
        using Stub = R (*)(IVirtualMachine* a_vm, std::uint32_t a_stackID, Base* a_base, A0 a_arg0, A1 a_arg1, A2 a_arg2);

        bool MarshallAndDispatch(Variable& a_baseValue, IVirtualMachine& a_vm, std::uint32_t a_stackID,
            Variable& a_resultValue, const StackFrame& a_frame) const override  // 16
        {
            const Stack* stack = a_frame.parent;
            std::uint32_t page = stack->GetPageForFrame(&a_frame);
            A0 arg0 = UnpackArgument<A0>(a_frame, 0, page, a_vm);
            A1 arg1 = UnpackArgument<A1>(a_frame, 1, page, a_vm);
            A2 arg2 = UnpackArgument<A2>(a_frame, 2, page, a_vm);
            Stub callback = stub;
            Base* base = UnpackObject<Base>(a_baseValue, a_vm);
            if (!base) {
                return false;
            }
            R value = callback(&a_vm, a_stackID, base, arg0, arg1, arg2);
            Variable result = PackObject(value, a_vm);
            a_resultValue = result;
            return true;
        }

        Stub stub;  // 50
    };

    extern template class NativeFunction3<TESObjectREFR, Actor*, TESNPC*, std::uint32_t, BGSEncounterZone*>;
}
