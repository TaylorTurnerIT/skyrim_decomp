// Source exposure: mixed (community headers, symbol facts, pinned-image analysis).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image analysis
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xf09600 NiSkinInstance::CopyMembers
// 0xf096e0 NiSkinInstance::LinkObject
// 0xf09ab0 NiSkinInstance::NiSkinInstance
// 0xf09fe0 NiSkinInstance::GetBoneToRootParentTransform
// 0xf0a190 NiSkinInstance::NeedClone
// 0xf0a290 NiSkinInstance::PostCopy
// 0xf0a420 NiSkinInstance::BuildBoneWorldTranformArray
// Adapted bodies: none
// CI hash: 0xf09ab0 ??0NiSkinInstance@@QEAA@PEAV0@AEAVNiCloningProcess@@@Z
#include "NiSkinInstance_f09600.h"

// Allocates the bone world-transform pointer table and populates it from each bone's world transform.
void NiSkinInstance::BuildBoneWorldTranformArray()
{
	const std::uint32_t count = skinData->bones;
	boneWorldTransforms = static_cast<const NiTransform**>(NiMalloc(static_cast<std::size_t>(count) * sizeof(const NiTransform*)));
	for (std::uint32_t i = 0; i < count; ++i) {
		NiAVObject* bone = bones[i];
		boneWorldTransforms[i] = bone ? &bone->world : nullptr;
	}
}

// Copies base object state and skin data/partition smart pointers into a cloned instance.
void NiSkinInstance::CopyMembers(NiSkinInstance* a_dest, NiCloningProcess& a_cloning)
{
	NiObject_CopyMembers(this, a_dest, a_cloning);
	a_dest->skinData = skinData;
	a_dest->skinPartition = skinPartition;
}

// Links skin data, partition, root parent, and bone pointers from the stream and builds the world transform table.
void NiSkinInstance::LinkObject(NiStream& a_stream)
{
	NiObject::LinkObject(a_stream);
	skinData = static_cast<NiSkinData*>(a_stream.GetObjectFromLinkID());
	skinPartition = static_cast<NiSkinPartition*>(a_stream.GetObjectFromLinkID());
	rootParent = static_cast<NiAVObject*>(a_stream.GetObjectFromLinkID());
	const std::uint32_t count = a_stream.GetNumberOfLinkIDs();
	bones = static_cast<NiAVObject**>(NiMalloc(static_cast<std::size_t>(count) * sizeof(NiAVObject*)));
	for (std::uint32_t i = 0; i < count; ++i) {
		bones[i] = static_cast<NiAVObject*>(a_stream.GetObjectFromLinkID());
	}
	BuildBoneWorldTranformArray();
}

// Constructs a skin instance by initializing members and copying from another instance during cloning.
NiSkinInstance::NiSkinInstance(NiSkinInstance* a_other, NiCloningProcess& a_cloning) :
	rootParent(nullptr),
	bones(nullptr),
	boneWorldTransforms(nullptr),
	numMatrices(0),
	numRegisters(0),
	allocatedSize(0),
	boneMatrices(nullptr),
	prevBoneMatrices(nullptr),
	skinToWorldWorldToSkinMatrix(nullptr)
{
	a_other->CopyMembers(this, a_cloning);
	a_other->PostCopy(this, a_cloning);
}

// Computes the transform from a bone node to the root parent or common ancestor.
void NiSkinInstance::GetBoneToRootParentTransform(NiTransform& a_out, std::uint32_t a_boneIndex)
{
	NiAVObject* bone = bones[a_boneIndex];
	NiAVObject* root = rootParent;
	NiAVObject* ancestor;
	if (!root) {
		ancestor = nullptr;
	} else {
		for (ancestor = bone; ancestor; ancestor = ancestor->parent) {
			if (ancestor == root) {
				goto found_ancestor;
			}
		}
		ancestor = FindCommonAncestor(bone, root->parent);
	}
found_ancestor:
	if (bone == ancestor) {
		a_out.MakeIdentity();
		return;
	}
	GetBoneToRPHelper(bone->parent, ancestor, a_out);
	a_out = a_out * bone->local;
}

// Rebinds cloned root and bone pointers on a copied skin instance and builds world transforms.
void NiSkinInstance::PostCopy(NiSkinInstance* a_dest, NiCloningProcess& a_cloning)
{
	NiObject* clone;
	a_dest->rootParent = static_cast<NiAVObject*>(
		a_cloning.GetClone(rootParent, clone) ? clone : rootParent);

	const std::uint32_t count = skinData->bones;
	a_dest->bones = static_cast<NiAVObject**>(NiMalloc(static_cast<std::size_t>(count) * sizeof(NiAVObject*)));
	for (std::uint32_t i = 0; i < count; ++i) {
		a_dest->bones[i] = static_cast<NiAVObject*>(
			a_cloning.GetClone(bones[i], clone) ? clone : bones[i]);
	}

	a_dest->BuildBoneWorldTranformArray();
}

// Returns whether the root parent or any bone already has a clone entry.
bool NiSkinInstance::NeedClone(NiCloningProcess& a_cloning) const
{
	NiObject* clone;
	if (a_cloning.GetClone(rootParent, clone)) {
		return true;
	}
	const std::uint32_t boneCount = skinData->bones;
	for (int i = 0; i < boneCount; ++i) {
		if (a_cloning.GetClone(bones[i], clone)) {
			return true;
		}
	}
	return false;
}
