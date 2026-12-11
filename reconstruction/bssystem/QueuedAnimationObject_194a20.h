// Source exposure: mixed (community headers; CrashLogger PDB names; symbol files; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// QueuedAnimationObject, QueuedAnimationObject::QueuedAnimationObject, QueuedAnimationObject::~QueuedAnimationObject, QueuedAnimationObject::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// TESModel: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// BSModelDB, BSModelDB::DBTraits, BSModelDB::DBTraits::ArgsType, QueuedAnimationObject::pModel: SYMBOLS(fo4-pdb) STANDIN; identification at these addresses is inferred
// QueuedAnimationObject::Function194ac0, g_tls_0x5d4, Function1eb580, Function1d1790: GUESS(low) STANDIN
// ArgsType::LODmult, ArgsType::texLoadLevel, ArgsType::unk8, ArgsType::unk9, ArgsType::unkA, ArgsType::postProcess: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include "QueuedModel_19c220.h"

#include <cstddef>
#include <cstdint>

class TESModel;

extern __declspec(thread) std::uint32_t g_tls_0x5d4;

class BSModelDB
{
public:
    class DBTraits
    {
    public:
        struct ArgsType
        {
            std::uint32_t LODmult;       // 00
            std::uint32_t texLoadLevel;  // 04
            bool          unk8;          // 08
            bool          unk9;          // 09
            bool          unkA;          // 0A
            bool          postProcess;   // 0B
        };
        static_assert(sizeof(ArgsType) == 0xC, "ArgsType size");
    };
};

void Function1eb580(TESModel* a_model, void* a_task, std::uint32_t a_tlsValue);

class QueuedAnimationObject : public QueuedModel
{
public:
    QueuedAnimationObject(TESModel* a_model, std::uint32_t a_priority);
    ~QueuedAnimationObject() override = default;

    void Function194ac0();
    void Function1d1790(TESModel* a_model, BSModelDB::DBTraits::ArgsType* a_args);

    TESModel* pModel;  // 90
};
static_assert(offsetof(QueuedAnimationObject, pModel) == 0x90, "QueuedAnimationObject::pModel offset");
static_assert(sizeof(QueuedAnimationObject) == 0x98, "QueuedAnimationObject size");
