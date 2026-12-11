// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none
// 0x194a20 QueuedAnimationObject::QueuedAnimationObject
// CI hash: 0x194a20 ??0QueuedAnimationObject@@QEAA@PEAVTESModel@@I@Z
// 0x194ac0 QueuedAnimationObject::Function194ac0
// CI hash: 0x194ac0 ?Function194ac0@QueuedAnimationObject@@QEAAXXZ
// 0x19bfd0 QueuedAnimationObject::dtor_deleting
// CI hash: 0x19bfd0 ??_GQueuedAnimationObject@@UEAAPEAXI@Z
#include "QueuedAnimationObject_194a20.h"

QueuedAnimationObject::QueuedAnimationObject(TESModel* a_model, std::uint32_t a_priority) :
    QueuedModel(a_priority),
    pModel(a_model)
{
}

// Requests the model with fixed load arguments and keeps the earlier count when it grew.
void QueuedAnimationObject::Function194ac0()
{
    Function1eb580(pModel, this, g_tls_0x5d4);
    const std::uint32_t previous = unk80;
    BSModelDB::DBTraits::ArgsType args;
    args.LODmult = 0;
    args.texLoadLevel = 3;
    args.unk8 = true;
    args.unk9 = false;
    args.unkA = true;
    args.postProcess = true;
    Function1d1790(pModel, &args);
    if (previous < unk80) {
        unk88 = previous;
    }
}
