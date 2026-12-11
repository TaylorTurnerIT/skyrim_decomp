// Source exposure: mixed (the pinned image listing and its RTTI; community declarations in NativeFunctionBase.h and IVirtualMachine.h).
// Code origin: reconstruction written from the pinned image listing, on the community declarations in NativeFunctionBase.h and IVirtualMachine.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xa5ab00 BSScript::NativeFunction3<TESObjectREFR, Actor*, TESNPC*, std::uint32_t, BGSEncounterZone*>::MarshallAndDispatch
// CI hash: 0xa5ab00 ?MarshallAndDispatch@?$NativeFunction3@VTESObjectREFR@@PEAVActor@@PEAVTESNPC@@IPEAVBGSEncounterZone@@@BSScript@@UEBA_NAEAVVariable@2@AEAVIVirtualMachine@2@I0AEBVStackFrame@2@@Z
// Adapted bodies: the inlined UnpackObject call in IVirtualMachine.h is adapted from CommonLibSSE-NG@b93280e src/RE/P/PackUnpack.cpp (MIT) as stated there.
#include "NativeFunction3_a5ab00.h"

template class BSScript::NativeFunction3<TESObjectREFR, Actor*, TESNPC*, std::uint32_t, BGSEncounterZone*>;
