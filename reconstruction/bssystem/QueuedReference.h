// Source exposure: mixed (community headers; CrashLogger PDB names; symbol files; the pinned image listing).
// Code origin: original partial layout shared by the queued reference units.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// QueuedReference: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// QueuedFile: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) SYMBOLS(fo4-pdb) STANDIN
// BSPointerHandle, TESObjectREFR: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// QueuedReferenceSecondaryBase, SubObj, data, unk08, unk18, unk20, unk270, unk278, unk40, unk58, handle: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

class TESObjectREFR;

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& a_rhs) :
        handle(a_rhs.handle)
    {
    }

    std::uint32_t handle;  // 00
};

// RULE-EXCEPTION: R1, partial view of the class: QueuedFile.h declares the whole class; the queued units of this
// header need only its size, a constructor and the virtual destructor. Bases and layout beyond them are guesses.
class QueuedFile
{
public:
    QueuedFile(std::uint32_t a_priority, QueuedFile* a_parent);
    virtual ~QueuedFile();  // 00

    std::uint8_t  unk08[0x10];  // 08
    std::uint64_t unk18;        // 18
    std::uint8_t  unk20[0x18];  // 20
};
static_assert(sizeof(QueuedFile) == 0x38, "QueuedFile size");

class SubObj
{
public:
    ~SubObj();

    std::uint8_t data[0x270];  // 00
    void*        unk270;       // 270
    std::uint8_t unk278[0x10];  // 278
};
static_assert(sizeof(SubObj) == 0x288, "SubObj size");

class QueuedReferenceSecondaryBase
{
public:
    virtual ~QueuedReferenceSecondaryBase();  // 00
};

// Partial view: the members after the secondary base are only partly known.
class QueuedReference : public QueuedFile, public QueuedReferenceSecondaryBase
{
public:
    QueuedReference(BSPointerHandle<TESObjectREFR> a_ref, std::uint32_t a_priority);
    ~QueuedReference() override = default;

    std::uint8_t unk40[0x18];  // 40
    SubObj       unk58;        // 58
};
static_assert(sizeof(QueuedReference) == 0x2E0, "QueuedReference size");
