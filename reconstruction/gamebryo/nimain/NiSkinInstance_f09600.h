// Source exposure: mixed (community headers, symbol facts, pinned-image analysis).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image analysis
// NiSkinInstance: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) EXE_RTTI
// NiSkinInstance::CreateClone, NiSkinInstance::LinkObject: CRASHLOGGER_PDB(59818@2026.10.24) SYMBOLS(tesv-2013-map) SYMBOLS(fo4-pdb)
// NiSkinInstance::CopyMembers, NiSkinInstance::PostCopy, NiSkinInstance::NeedClone: SYMBOLS(tesv-2013-map) SYMBOLS(fo4-pdb)
// NiSkinInstance::GetBoneToRootParentTransform, NiSkinInstance::GetBoneToRPHelper: SYMBOLS(fo4-pdb)
// NiSkinInstance::NiSkinInstance (clone constructor): GUESS(low)
// NiObject::CopyMembers: SYMBOLS(tesv-2013-map)
// skinData, skinPartition, rootParent, bones, boneWorldTransforms, frameID, numMatrices, numRegisters, allocatedSize, boneMatrices, prevBoneMatrices, skinToWorldWorldToSkinMatrix, lock, parent, local, world, rotate, translate, scale, x, y, z, entry: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiMalloc, BuildBoneWorldTranformArray: SYMBOLS(tesv-2013-map)
// InitializeCriticalSection: GUESS(low)
// SkinInstanceLock, DebugInfo, LockCount, RecursionCount, OwningThread, LockSemaphore, SpinCount: GUESS(low)
// FindCommonAncestor, MakeIdentity: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include "bscore/MemoryManager.h"
#include "gamebryo/nimain/NiObject.h"
#include "gamebryo/nimain/NiPointer_ef9cc0.h"
#include "gamebryo/nimain/NiTransform_f09600.h"
#include "gamebryo/nimain/NiStream_f06bd0.h"
#include "gamebryo/nimain/NiAVObject_f09600.h"
#include "gamebryo/nimain/NiSkinData_f0db80.h"

// NiObject_CopyMembers: GUESS(low); a free-function stand-in for NiObject::CopyMembers, which the 2013 map lists as an own function.
void NiObject_CopyMembers(NiObject* a_src, NiObject* a_dest, NiCloningProcess& a_cloning);

// The Windows SDK declares InitializeCriticalSection(LPCRITICAL_SECTION) in synchapi.h. SkinInstanceLock has the field layout of
// RTL_CRITICAL_SECTION (winnt.h) and stands for the critical-section lock member of NiSkinInstance.
struct SkinInstanceLock;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(SkinInstanceLock* a_lock);

struct SkinInstanceLock
{
	SkinInstanceLock()
	{
		InitializeCriticalSection(this);
	}

	~SkinInstanceLock();

	void*         DebugInfo;       // 00
	std::int32_t  LockCount;       // 08
	std::int32_t  RecursionCount;  // 0C
	void*         OwningThread;    // 10
	void*         LockSemaphore;   // 18
	std::uint64_t SpinCount;       // 20
};
static_assert(sizeof(SkinInstanceLock) == 0x28, "SkinInstanceLock size");

class NiSkinInstance : public NiObject
{
public:
	static void* operator new(std::size_t a_size)
	{
		return MemoryManager::Instance().Allocate(a_size, 0, false);
	}

	NiSkinInstance();
	NiSkinInstance(NiSkinInstance* a_other, NiCloningProcess& a_cloning);
	~NiSkinInstance() override;
	const NiRTTI* GetRTTI() const override;
	NiObject* CreateClone(NiCloningProcess& a_cloning) override;
	void LoadBinary(NiStream& a_stream) override;
	void LinkObject(NiStream& a_stream) override;
	bool RegisterStreamables(NiStream& a_stream) override;
	void SaveBinary(NiStream& a_stream) override;
	bool IsEqual(NiObject* a_object) override;
	void PostLinkObject(NiStream& a_stream) override;
	virtual void Unk_25();

	bool NeedClone(NiCloningProcess& a_cloning) const;

	// noinline: listed as an own function in the 2013 map and the Fallout 4 PDB (labels above)
	__declspec(noinline) void CopyMembers(NiSkinInstance* a_dest, NiCloningProcess& a_cloning);
	// noinline: listed as an own function in the 2013 map and the Fallout 4 PDB (labels above)
	__declspec(noinline) void PostCopy(NiSkinInstance* a_dest, NiCloningProcess& a_cloning);
	void GetBoneToRootParentTransform(NiTransform& a_out, std::uint32_t a_boneIndex);
	void GetBoneToRPHelper(NiAVObject* a_node, NiAVObject* a_ancestor, NiTransform& a_out);
	NiAVObject* FindCommonAncestor(NiAVObject* a_first, NiAVObject* a_second);

	void BuildBoneWorldTranformArray();

	NiPointer<NiSkinData>      skinData;                      // 10
	NiPointer<NiSkinPartition> skinPartition;                 // 18
	NiAVObject*                rootParent;                    // 20
	NiAVObject**               bones;                         // 28
	const NiTransform**        boneWorldTransforms;           // 30
	std::uint32_t              frameID{ 0xFFFFFFFF };         // 38
	std::uint32_t              numMatrices;                   // 3C
	std::uint32_t              numRegisters;                  // 40
	std::uint32_t              allocatedSize;                 // 44
	void*                      boneMatrices;                  // 48
	void*                      prevBoneMatrices;              // 50
	void*                      skinToWorldWorldToSkinMatrix;  // 58
	SkinInstanceLock           lock;                          // 60
};
static_assert(sizeof(NiSkinInstance) == 0x88, "NiSkinInstance size");
