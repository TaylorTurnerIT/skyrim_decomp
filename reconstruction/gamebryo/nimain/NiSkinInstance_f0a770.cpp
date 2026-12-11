// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf0a770 NiSkinInstance::~NiSkinInstance
// Adapted bodies: none
#include "NiSkinInstance_f0a770.h"

// Free bone arrays and matrix buffers, destroy the lock, then release smart pointers and base.
NiSkinInstance::~NiSkinInstance()
{
    NiFree(bones);
    NiFree(boneWorldTransforms);
    NiAlignedFree(boneMatrices);
    NiAlignedFree(prevBoneMatrices);
    DeleteCriticalSection(&lock);
}
