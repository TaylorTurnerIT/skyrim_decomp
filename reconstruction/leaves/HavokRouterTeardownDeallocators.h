// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Source exposure: mixed (the pinned image listing and RTTI; CrashLogger PDB boundaries and names; CommonLibSSE-NG declarations; meh321 Address Library names).
// Boundary source: CRASHLOGGER_PDB(59818@2026.10.24)
// Code origin: original custom-allocator deleting-destructor template.
// HavokRouterTeardownDeallocators, Delete_ method prefix, Layout suffix and member offsets names: GUESS(low) STANDIN; each layout is a partial view, original ownership unknown
// hkReferencedObjectLockLayout, hkbNodeInternalStateInfoLayout, hkbBlenderGeneratorChildLayout, hkbEvaluateHandleModifierLayout, hkbGetHandleOnBoneModifierLayout, hkbMirroredSkeletonInfoLayout: EXE_RTTI STANDIN
// hkbPoweredRagdollControlsModifierLayout, hkbRegisteredGeneratorLayout, hkbProjectDataLayout, hkMoppBvTreeShapeBaseLayout, hkpConvexTransformShapeLayout, hkpConvexTranslateShapeLayout: EXE_RTTI STANDIN
// hkpTransformShapeLayout, hkpCompressedSampledHeightFieldShapeLayout, hkpTriSampledHeightFieldBvTreeShapeLayout, hkpActionLayout, hkpConstraintChainInstanceActionLayout, hkpCollisionCallbackUtilLayout: EXE_RTTI STANDIN
// hkpDisplayBindingData_RigidBodyLayout, BSCyclicBlendTransitionGeneratorLayout, BSEventEveryNEventsModifierLayout, hkaBoneAttachmentLayout, hkxMesh_UserChannelInfoLayout, hkxMaterialEffectLayout: EXE_RTTI STANDIN
// hkxSparselyAnimatedEnumLayout, hkxTextureFileLayout, BasicArrayImplementation_uint8Layout, ArrayOfTuplesImplementationLayout, ByteArrayImplementationLayout, hkDataClassDictLayout: EXE_RTTI STANDIN
// hkDataObjectDictLayout, hkpSymmetricAgentLinearCast_hkpMultiRayConvexAgentLayout, hkpMultiRayConvexAgentLayout, hkbBehaviorEventsInfoLayout, hkbSetNodePropertyCommandLayout, hkpSymmetricAgent_hkpHeightFieldAgentLayout: EXE_RTTI STANDIN
// hkpSymmetricAgentLinearCast_hkpHeightFieldAgentLayout, hkpHeightFieldAgentLayout: EXE_RTTI STANDIN
// hkpShapeContainer_vftable, hkpSingleShapeContainer_vftable, hkMoppBvTreeShapeBase_vftable, hkpAction_vftable, hkpConstraintListener_vftable: EXE_RTTI
// hkDataRefCounted_vftable, hkDataClassDict_vftable, hkDataObjectDict_vftable, hkpHeightFieldAgent_vftable: EXE_RTTI
// BasicArrayImplementation_uint8_vftable, ArrayOfTuplesImplementation_vftable: EXE_RTTI
// HkpSingleShapeContainerLayout: EXE_RTTI STANDIN
// hkpSingleShapeContainer::childShape, hkbProjectData::stringData, hkMoppBvTreeShapeBase::code, hkpAction::name: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); used for the same offsets of the Layout views
// hkStringPtr_Destroy: GUESS(medium); the community layout of hkpAction types the member it runs on as hkStringPtr
// hkbBindable_Destroy: GUESS(low); owner class from CrashLogger and meh321 placeholder names
// hkpSampledHeightFieldShape_Destroy: GUESS(low); owner class from a placeholder name in meh321/AddressLibraryDatabase@0379cb6, used with permission
// HkDataRefCountedLayout: GUESS(low) STANDIN
// StoreTable, unk90, RemoveReferenceIfSet, ReleaseReference, ReleaseArray, FreeTeardownObject, Destroy: GUESS(low)
// hkMemoryAllocator::BlockFree: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); the third allocator slot and its arguments, which HavokRouterArrayDeallocatorsBlockHeap stands in for
// Adapted bodies: none
#pragma once

#include <cstdint>

#include "HavokRouterArrayDeallocators.h"
#include "bshavok/hkArray.h"
#include "bshavok/hkRefPtr.h"
#include "bshavok/hkReferencedObject_aa26b0.h"
#include "bshavok/hkStringPtr_aa7850.h"

// Windows API import: DeleteCriticalSection (KERNEL32).
extern "C" void (*const DeleteCriticalSectionSlot17c8248)(void* criticalSection);
extern "C" void hkStringPtr_Destroy(hkStringPtr* string);
extern "C" void CleanupTargetb5c710(void* member);
extern "C" void hkbBindable_Destroy(void* object);
extern "C" void hkpSampledHeightFieldShape_Destroy(void* object);
extern "C" void CleanupTargetc480e0(void* object);
extern "C" void ObjectCleanupTargetc62960(void* object);
extern "C" void ObjectCleanupTargetc62ae0(void* object);
extern "C" void CleanupTargetca1fb0(void* object);
extern "C" unsigned char hkpShapeContainer_vftable[];
extern "C" unsigned char hkpSingleShapeContainer_vftable[];
extern "C" unsigned char hkMoppBvTreeShapeBase_vftable[];
extern "C" unsigned char hkpAction_vftable[];
extern "C" unsigned char hkpConstraintListener_vftable[];
extern "C" unsigned char hkDataRefCounted_vftable[];
extern "C" unsigned char hkDataClassDict_vftable[];
extern "C" unsigned char hkDataObjectDict_vftable[];
extern "C" unsigned char BasicArrayImplementation_uint8_vftable[];
extern "C" unsigned char ArrayOfTuplesImplementation_vftable[];
extern "C" unsigned char hkpHeightFieldAgent_vftable[];

// guess: an object that deletes itself when its count reaches zero.
struct HkDataRefCountedLayout
{
    virtual ~HkDataRefCountedLayout();
    unsigned char unk08[0x4];
    int referenceCount;

    inline void RemoveReference()
    {
        --referenceCount;
        if (referenceCount == 0)
        {
            delete this;
        }
    }
};

// guess: stores a primary table, as the inlined destructor of an intermediate class does.
inline void StoreTable(hkReferencedObject* object, void* table)
{
    *reinterpret_cast<void**>(object) = table;
}

// guess: drops the reference, if any. The pointer keeps its value.
inline void RemoveReferenceIfSet(hkReferencedObject* object)
{
    if (object != nullptr)
    {
        object->RemoveReference();
    }
}

inline void RemoveReferenceIfSet(HkDataRefCountedLayout* object)
{
    if (object != nullptr)
    {
        object->RemoveReference();
    }
}

// guess: drops the held reference, if any, and clears the pointer.
template <class T>
inline void ReleaseReference(hkRefPtr<T>& pointer)
{
    RemoveReferenceIfSet(pointer._ptr);
    pointer._ptr = nullptr;
}

// guess: empties the array and frees its storage unless the sign bit of the capacity says it is not owned.
template <class T>
inline void ReleaseArray(hkArray<T>& array, HavokRouterArrayDeallocatorsContainerAllocator* allocator)
{
    int capacity = array._capacityAndFlags;
    array._size = 0;
    if (capacity >= 0)
    {
        allocator->table->bufFree(allocator, array._data, (capacity & 0x3fffffff) * static_cast<int>(sizeof(T)));
    }
    array._data = nullptr;
    array._capacityAndFlags = static_cast<int>(0x80000000u);
}

// guess: the free half of the scalar deleting destructor. sizeof(Object) is the size the target passes.
template <class Object>
inline void* FreeTeardownObject(Object* object, unsigned int flags)
{
    if ((flags & 1u) != 0u)
    {
        if ((flags & 4u) == 0u)
        {
            unsigned short tagged = object->memSizeAndFlags;
            int allocSize = (tagged == 0xffffu) ? static_cast<int>(sizeof(Object)) : tagged;
            HavokRouterArrayDeallocatorsMemoryRouter* router = static_cast<HavokRouterArrayDeallocatorsMemoryRouter*>(TlsGetValueSlot17c8418(RouterTlsSlot325a844));
            router->heap->BlockFree(object, allocSize);
        }
        else
        {
            GlobalDeallocTarget1177a80(object, sizeof(Object));
        }
    }
    return object;
}

// guess: the sub-object whose two tables RTTI names hkpSingleShapeContainer and its base hkpShapeContainer.
struct HkpSingleShapeContainerLayout
{
    void* table;
    hkReferencedObject* childShape;

    // guess: the inlined destructor. It drops the child shape and leaves the pointer set.
    inline void Destroy()
    {
        table = hkpSingleShapeContainer_vftable;
        RemoveReferenceIfSet(childShape);
        table = hkpShapeContainer_vftable;
    }
};

// guess: partial layout of hkReferencedObjectLock.
struct hkReferencedObjectLockLayout : hkReferencedObject
{
    unsigned char unk10[0x18];
    unsigned char criticalSection28[0x28];
};
static_assert(sizeof(hkReferencedObjectLockLayout) == 80, "hkReferencedObjectLockLayout size");

// guess: partial layout of hkbNodeInternalStateInfo.
struct hkbNodeInternalStateInfoLayout : hkReferencedObject
{
    unsigned char unk10[0x50];
    hkStringPtr string60;
    hkRefPtr<hkReferencedObject> reference68;
    unsigned char unk70[0x8];
};
static_assert(sizeof(hkbNodeInternalStateInfoLayout) == 120, "hkbNodeInternalStateInfoLayout size");

// guess: partial layout of hkbBlenderGeneratorChild.
struct hkbBlenderGeneratorChildLayout : hkReferencedObject
{
    unsigned char unk10[0x28];
    hkRefPtr<hkReferencedObject> reference38;
    unsigned char unk40[0x10];
};
static_assert(sizeof(hkbBlenderGeneratorChildLayout) == 80, "hkbBlenderGeneratorChildLayout size");

// guess: partial layout of hkbEvaluateHandleModifier.
struct hkbEvaluateHandleModifierLayout : hkReferencedObject
{
    unsigned char unk10[0x28];
    hkStringPtr string38;
    unsigned char unk40[0x10];
    hkRefPtr<hkReferencedObject> reference50;
    unsigned char unk58[0x38];
    hkBaseObject unk90;
    unsigned char unk98[0x58];
};
static_assert(sizeof(hkbEvaluateHandleModifierLayout) == 240, "hkbEvaluateHandleModifierLayout size");

// guess: partial layout of hkbGetHandleOnBoneModifier.
struct hkbGetHandleOnBoneModifierLayout : hkReferencedObject
{
    unsigned char unk10[0x28];
    hkStringPtr string38;
    unsigned char unk40[0x10];
    hkRefPtr<hkReferencedObject> reference50;
    hkStringPtr string58;
    unsigned char unk60[0x8];
};
static_assert(sizeof(hkbGetHandleOnBoneModifierLayout) == 104, "hkbGetHandleOnBoneModifierLayout size");

// guess: partial layout of hkbMirroredSkeletonInfo.
struct hkbMirroredSkeletonInfoLayout : hkReferencedObject
{
    unsigned char unk10[0x10];
    hkArray<std::int16_t> array20;
};
static_assert(sizeof(hkbMirroredSkeletonInfoLayout) == 48, "hkbMirroredSkeletonInfoLayout size");

// guess: partial layout of hkbPoweredRagdollControlsModifier.
struct hkbPoweredRagdollControlsModifierLayout : hkReferencedObject
{
    unsigned char unk10[0x28];
    hkStringPtr string38;
    unsigned char unk40[0x30];
    hkRefPtr<hkReferencedObject> reference70;
    unsigned char unk78[0x8];
    hkRefPtr<hkReferencedObject> reference80;
    unsigned char unk88[0x8];
};
static_assert(sizeof(hkbPoweredRagdollControlsModifierLayout) == 144, "hkbPoweredRagdollControlsModifierLayout size");

// guess: partial layout of hkbRegisteredGenerator.
struct hkbRegisteredGeneratorLayout : hkReferencedObject
{
    unsigned char unk10[0x20];
    hkRefPtr<hkReferencedObject> reference30;
    unsigned char unk38[0x28];
};
static_assert(sizeof(hkbRegisteredGeneratorLayout) == 96, "hkbRegisteredGeneratorLayout size");

// guess: partial layout of hkbProjectData.
struct hkbProjectDataLayout : hkReferencedObject
{
    unsigned char unk10[0x10];
    hkRefPtr<hkReferencedObject> stringData;
    unsigned char unk28[0x8];
};
static_assert(sizeof(hkbProjectDataLayout) == 48, "hkbProjectDataLayout size");

// guess: partial layout of hkMoppBvTreeShapeBase.
struct hkMoppBvTreeShapeBaseLayout : hkReferencedObject
{
    unsigned char unk10[0x18];
    hkReferencedObject* code;
    unsigned char unk30[0x20];
};
static_assert(sizeof(hkMoppBvTreeShapeBaseLayout) == 80, "hkMoppBvTreeShapeBaseLayout size");

// guess: partial layout of hkpConvexTransformShape.
struct hkpConvexTransformShapeLayout : hkReferencedObject
{
    unsigned char unk10[0x18];
    HkpSingleShapeContainerLayout container;
    unsigned char unk38[0x48];
};
static_assert(sizeof(hkpConvexTransformShapeLayout) == 128, "hkpConvexTransformShapeLayout size");

// guess: partial layout of hkpConvexTranslateShape.
struct hkpConvexTranslateShapeLayout : hkReferencedObject
{
    unsigned char unk10[0x18];
    HkpSingleShapeContainerLayout container;
    unsigned char unk38[0x18];
};
static_assert(sizeof(hkpConvexTranslateShapeLayout) == 80, "hkpConvexTranslateShapeLayout size");

// guess: partial layout of hkpTransformShape.
struct hkpTransformShapeLayout : hkReferencedObject
{
    unsigned char unk10[0x10];
    HkpSingleShapeContainerLayout container;
    unsigned char unk30[0x60];
};
static_assert(sizeof(hkpTransformShapeLayout) == 144, "hkpTransformShapeLayout size");

// guess: partial layout of hkpCompressedSampledHeightFieldShape.
struct hkpCompressedSampledHeightFieldShapeLayout : hkReferencedObject
{
    unsigned char unk10[0x60];
    hkArray<std::int16_t> array70;
    unsigned char unk80[0x10];
};
static_assert(sizeof(hkpCompressedSampledHeightFieldShapeLayout) == 144, "hkpCompressedSampledHeightFieldShapeLayout size");

// guess: partial layout of hkpTriSampledHeightFieldBvTreeShape.
struct hkpTriSampledHeightFieldBvTreeShapeLayout : hkReferencedObject
{
    unsigned char unk10[0x18];
    HkpSingleShapeContainerLayout container;
    unsigned char unk38[0x18];
};
static_assert(sizeof(hkpTriSampledHeightFieldBvTreeShapeLayout) == 80, "hkpTriSampledHeightFieldBvTreeShapeLayout size");

// guess: partial layout of hkpAction.
struct hkpActionLayout : hkReferencedObject
{
    unsigned char unk10[0x18];
    hkStringPtr name;
};
static_assert(sizeof(hkpActionLayout) == 48, "hkpActionLayout size");

// guess: partial layout of hkpConstraintChainInstanceAction.
struct hkpConstraintChainInstanceActionLayout : hkReferencedObject
{
    unsigned char unk10[0x18];
    hkStringPtr name;
    unsigned char unk30[0x8];
};
static_assert(sizeof(hkpConstraintChainInstanceActionLayout) == 56, "hkpConstraintChainInstanceActionLayout size");

// guess: partial layout of hkpCollisionCallbackUtil.
struct hkpCollisionCallbackUtilLayout : hkReferencedObject
{
    unsigned char unk10[0x10];
    void* table20;
    void* member28;
    unsigned char unk30[0x48];
};
static_assert(sizeof(hkpCollisionCallbackUtilLayout) == 120, "hkpCollisionCallbackUtilLayout size");

// guess: partial layout of hkpDisplayBindingData::RigidBody.
struct hkpDisplayBindingData_RigidBodyLayout : hkReferencedObject
{
    hkRefPtr<hkReferencedObject> reference10;
    hkRefPtr<hkReferencedObject> reference18;
    unsigned char unk20[0x40];
};
static_assert(sizeof(hkpDisplayBindingData_RigidBodyLayout) == 96, "hkpDisplayBindingData_RigidBodyLayout size");

// guess: partial layout of BSCyclicBlendTransitionGenerator.
struct BSCyclicBlendTransitionGeneratorLayout : hkReferencedObject
{
    unsigned char unk10[0x28];
    hkStringPtr string38;
    unsigned char unk40[0x20];
    hkRefPtr<hkReferencedObject> reference60;
    unsigned char unk68[0x8];
    hkRefPtr<hkReferencedObject> reference70;
    unsigned char unk78[0x38];
};
static_assert(sizeof(BSCyclicBlendTransitionGeneratorLayout) == 176, "BSCyclicBlendTransitionGeneratorLayout size");

// guess: partial layout of BSEventEveryNEventsModifier.
struct BSEventEveryNEventsModifierLayout : hkReferencedObject
{
    unsigned char unk10[0x28];
    hkStringPtr string38;
    unsigned char unk40[0x18];
    hkRefPtr<hkReferencedObject> reference58;
    unsigned char unk60[0x8];
    hkRefPtr<hkReferencedObject> reference68;
    unsigned char unk70[0x10];
};
static_assert(sizeof(BSEventEveryNEventsModifierLayout) == 128, "BSEventEveryNEventsModifierLayout size");

// guess: partial layout of hkaBoneAttachment.
struct hkaBoneAttachmentLayout : hkReferencedObject
{
    hkStringPtr string10;
    unsigned char unk18[0x48];
    hkRefPtr<hkReferencedObject> reference60;
    hkStringPtr string68;
    unsigned char unk70[0x10];
};
static_assert(sizeof(hkaBoneAttachmentLayout) == 128, "hkaBoneAttachmentLayout size");

// guess: partial layout of hkxMesh::UserChannelInfo.
struct hkxMesh_UserChannelInfoLayout : hkReferencedObject
{
    unsigned char unk10[0x10];
    hkStringPtr string20;
    hkStringPtr string28;
};
static_assert(sizeof(hkxMesh_UserChannelInfoLayout) == 48, "hkxMesh_UserChannelInfoLayout size");

// guess: partial layout of hkxMaterialEffect.
struct hkxMaterialEffectLayout : hkReferencedObject
{
    hkStringPtr string10;
    unsigned char unk18[0x8];
    hkArray<std::uint8_t> array20;
};
static_assert(sizeof(hkxMaterialEffectLayout) == 48, "hkxMaterialEffectLayout size");

// guess: partial layout of hkxSparselyAnimatedEnum.
struct hkxSparselyAnimatedEnumLayout : hkReferencedObject
{
    unsigned char unk10[0x20];
    hkRefPtr<hkReferencedObject> reference30;
};
static_assert(sizeof(hkxSparselyAnimatedEnumLayout) == 56, "hkxSparselyAnimatedEnumLayout size");

// guess: partial layout of hkxTextureFile.
struct hkxTextureFileLayout : hkReferencedObject
{
    hkStringPtr string10;
    hkStringPtr string18;
    hkStringPtr string20;
};
static_assert(sizeof(hkxTextureFileLayout) == 40, "hkxTextureFileLayout size");

// guess: partial layout of BasicArrayImplementation<unsigned char, 1>.
struct BasicArrayImplementation_uint8Layout
{
    void* table;
    unsigned short memSizeAndFlags;
    unsigned char unk0a[0x6];
    hkArray<std::uint8_t> array10;
    HavokRouterArrayDeallocatorsContainerAllocator* allocator20;
};
static_assert(sizeof(BasicArrayImplementation_uint8Layout) == 40, "BasicArrayImplementation_uint8Layout size");

// guess: partial layout of ArrayOfTuplesImplementation.
struct ArrayOfTuplesImplementationLayout
{
    void* table;
    unsigned short memSizeAndFlags;
    unsigned char unk0a[0x6];
    HkDataRefCountedLayout* counted10;
    unsigned char unk18[0x8];
    HkDataRefCountedLayout* counted20;
};
static_assert(sizeof(ArrayOfTuplesImplementationLayout) == 40, "ArrayOfTuplesImplementationLayout size");

// guess: partial layout of ByteArrayImplementation.
struct ByteArrayImplementationLayout
{
    void* table;
    unsigned short memSizeAndFlags;
    unsigned char unk0a[0x6];
    hkArray<std::uint8_t> array10;
    HavokRouterArrayDeallocatorsContainerAllocator* allocator20;
};
static_assert(sizeof(ByteArrayImplementationLayout) == 40, "ByteArrayImplementationLayout size");

// guess: partial layout of hkDataClassDict.
struct hkDataClassDictLayout
{
    void* table;
    unsigned short memSizeAndFlags;
    unsigned char unk0a[0xe];
    hkRefPtr<hkReferencedObject> reference18;
    unsigned char unk20[0x8];
    hkRefPtr<HkDataRefCountedLayout> counted28;
    unsigned char unk30[0x30];
};
static_assert(sizeof(hkDataClassDictLayout) == 96, "hkDataClassDictLayout size");

// guess: partial layout of hkDataObjectDict.
struct hkDataObjectDictLayout
{
    void* table;
    unsigned short memSizeAndFlags;
    unsigned char unk0a[0x6];
    hkRefPtr<HkDataRefCountedLayout> counted10;
    unsigned char unk18[0x10];
};
static_assert(sizeof(hkDataObjectDictLayout) == 40, "hkDataObjectDictLayout size");

// guess: partial layout of hkpSymmetricAgentLinearCast<hkpMultiRayConvexAgent>.
struct hkpSymmetricAgentLinearCast_hkpMultiRayConvexAgentLayout : hkReferencedObject
{
    unsigned char unk10[0x8];
    hkArray<std::int16_t> array18;
    unsigned char unk28[0x8];
};
static_assert(sizeof(hkpSymmetricAgentLinearCast_hkpMultiRayConvexAgentLayout) == 48, "hkpSymmetricAgentLinearCast_hkpMultiRayConvexAgentLayout size");

// guess: partial layout of hkpMultiRayConvexAgent.
struct hkpMultiRayConvexAgentLayout : hkReferencedObject
{
    unsigned char unk10[0x8];
    hkArray<std::int16_t> array18;
    unsigned char unk28[0x8];
};
static_assert(sizeof(hkpMultiRayConvexAgentLayout) == 48, "hkpMultiRayConvexAgentLayout size");

// guess: partial layout of hkbBehaviorEventsInfo.
struct hkbBehaviorEventsInfoLayout : hkReferencedObject
{
    unsigned char unk10[0x8];
    hkArray<std::int16_t> array18;
    unsigned char unk28[0x8];
};
static_assert(sizeof(hkbBehaviorEventsInfoLayout) == 48, "hkbBehaviorEventsInfoLayout size");

// guess: partial layout of hkbSetNodePropertyCommand.
struct hkbSetNodePropertyCommandLayout : hkReferencedObject
{
    unsigned char unk10[0x8];
    hkStringPtr string18;
    hkStringPtr string20;
    unsigned char unk28[0x8];
};
static_assert(sizeof(hkbSetNodePropertyCommandLayout) == 48, "hkbSetNodePropertyCommandLayout size");

// guess: partial layout of hkpSymmetricAgent<hkpHeightFieldAgent>.
struct hkpSymmetricAgent_hkpHeightFieldAgentLayout : hkReferencedObject
{
    unsigned char unk10[0x8];
    hkArray<std::int16_t> array18;
};
static_assert(sizeof(hkpSymmetricAgent_hkpHeightFieldAgentLayout) == 40, "hkpSymmetricAgent_hkpHeightFieldAgentLayout size");

// guess: partial layout of hkpSymmetricAgentLinearCast<hkpHeightFieldAgent>.
struct hkpSymmetricAgentLinearCast_hkpHeightFieldAgentLayout : hkReferencedObject
{
    unsigned char unk10[0x8];
    hkArray<std::int16_t> array18;
};
static_assert(sizeof(hkpSymmetricAgentLinearCast_hkpHeightFieldAgentLayout) == 40, "hkpSymmetricAgentLinearCast_hkpHeightFieldAgentLayout size");

// guess: partial layout of hkpHeightFieldAgent.
struct hkpHeightFieldAgentLayout : hkReferencedObject
{
    unsigned char unk10[0x8];
    hkArray<std::int16_t> array18;
};
static_assert(sizeof(hkpHeightFieldAgentLayout) == 40, "hkpHeightFieldAgentLayout size");

struct HavokRouterTeardownDeallocators
{
    static void* Delete_hkReferencedObjectLock(hkReferencedObjectLockLayout* object, unsigned int flags);
    static void* Delete_hkbNodeInternalStateInfo(hkbNodeInternalStateInfoLayout* object, unsigned int flags);
    static void* Delete_hkbBlenderGeneratorChild(hkbBlenderGeneratorChildLayout* object, unsigned int flags);
    static void* Delete_hkbEvaluateHandleModifier(hkbEvaluateHandleModifierLayout* object, unsigned int flags);
    static void* Delete_hkbGetHandleOnBoneModifier(hkbGetHandleOnBoneModifierLayout* object, unsigned int flags);
    static void* Delete_hkbMirroredSkeletonInfo(hkbMirroredSkeletonInfoLayout* object, unsigned int flags);
    static void* Delete_hkbPoweredRagdollControlsModifier(hkbPoweredRagdollControlsModifierLayout* object, unsigned int flags);
    static void* Delete_hkbRegisteredGenerator(hkbRegisteredGeneratorLayout* object, unsigned int flags);
    static void* Delete_hkbProjectData(hkbProjectDataLayout* object, unsigned int flags);
    static void* Delete_hkMoppBvTreeShapeBase(hkMoppBvTreeShapeBaseLayout* object, unsigned int flags);
    static void* Delete_hkpConvexTransformShape(hkpConvexTransformShapeLayout* object, unsigned int flags);
    static void* Delete_hkpConvexTranslateShape(hkpConvexTranslateShapeLayout* object, unsigned int flags);
    static void* Delete_hkpTransformShape(hkpTransformShapeLayout* object, unsigned int flags);
    static void* Delete_hkpCompressedSampledHeightFieldShape(hkpCompressedSampledHeightFieldShapeLayout* object, unsigned int flags);
    static void* Delete_hkpTriSampledHeightFieldBvTreeShape(hkpTriSampledHeightFieldBvTreeShapeLayout* object, unsigned int flags);
    static void* Delete_hkpAction(hkpActionLayout* object, unsigned int flags);
    static void* Delete_hkpConstraintChainInstanceAction(hkpConstraintChainInstanceActionLayout* object, unsigned int flags);
    static void* Delete_hkpCollisionCallbackUtil(hkpCollisionCallbackUtilLayout* object, unsigned int flags);
    static void* Delete_hkpDisplayBindingData_RigidBody(hkpDisplayBindingData_RigidBodyLayout* object, unsigned int flags);
    static void* Delete_BSCyclicBlendTransitionGenerator(BSCyclicBlendTransitionGeneratorLayout* object, unsigned int flags);
    static void* Delete_BSEventEveryNEventsModifier(BSEventEveryNEventsModifierLayout* object, unsigned int flags);
    static void* Delete_hkaBoneAttachment(hkaBoneAttachmentLayout* object, unsigned int flags);
    static void* Delete_hkxMesh_UserChannelInfo(hkxMesh_UserChannelInfoLayout* object, unsigned int flags);
    static void* Delete_hkxMaterialEffect(hkxMaterialEffectLayout* object, unsigned int flags);
    static void* Delete_hkxSparselyAnimatedEnum(hkxSparselyAnimatedEnumLayout* object, unsigned int flags);
    static void* Delete_hkxTextureFile(hkxTextureFileLayout* object, unsigned int flags);
    static void* Delete_BasicArrayImplementation_uint8(BasicArrayImplementation_uint8Layout* object, unsigned int flags);
    static void* Delete_ArrayOfTuplesImplementation(ArrayOfTuplesImplementationLayout* object, unsigned int flags);
    static void* Delete_ByteArrayImplementation(ByteArrayImplementationLayout* object, unsigned int flags);
    static void* Delete_hkDataClassDict(hkDataClassDictLayout* object, unsigned int flags);
    static void* Delete_hkDataObjectDict(hkDataObjectDictLayout* object, unsigned int flags);
    static void* Delete_hkpSymmetricAgentLinearCast_hkpMultiRayConvexAgent(hkpSymmetricAgentLinearCast_hkpMultiRayConvexAgentLayout* object, unsigned int flags);
    static void* Delete_hkpMultiRayConvexAgent(hkpMultiRayConvexAgentLayout* object, unsigned int flags);
    static void* Delete_hkbBehaviorEventsInfo(hkbBehaviorEventsInfoLayout* object, unsigned int flags);
    static void* Delete_hkbSetNodePropertyCommand(hkbSetNodePropertyCommandLayout* object, unsigned int flags);
    static void* Delete_hkpSymmetricAgent_hkpHeightFieldAgent(hkpSymmetricAgent_hkpHeightFieldAgentLayout* object, unsigned int flags);
    static void* Delete_hkpSymmetricAgentLinearCast_hkpHeightFieldAgent(hkpSymmetricAgentLinearCast_hkpHeightFieldAgentLayout* object, unsigned int flags);
    static void* Delete_hkpHeightFieldAgent(hkpHeightFieldAgentLayout* object, unsigned int flags);
};
