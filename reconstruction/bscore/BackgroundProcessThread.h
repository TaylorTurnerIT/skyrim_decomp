// Source exposure: mixed (CrashLogger PDB names; symbol files; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// BackgroundProcessThread, BackgroundProcessThread::~BackgroundProcessThread, BackgroundProcessThread::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// BSTaskThread: SYMBOLS(fo4-pdb) STANDIN
// SubObject, unk08, unk68, unk70: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

void operator delete(void* a_ptr, std::size_t a_size) noexcept;

// Owned object with a virtual destructor.
class SubObject
{
public:
    virtual ~SubObject();  // 00
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BSTaskThread
{
public:
    virtual ~BSTaskThread();  // 00

    std::uint8_t unk08[0x60];  // 08
};
static_assert(sizeof(BSTaskThread) == 0x68, "BSTaskThread size");

class BackgroundProcessThread : public BSTaskThread
{
public:
    ~BackgroundProcessThread() override;

    std::uint32_t unk68;  // 68
    SubObject*    unk70;  // 70
};
static_assert(sizeof(BackgroundProcessThread) == 0x78, "BackgroundProcessThread size");
static_assert(offsetof(BackgroundProcessThread, unk70) == 0x70, "BackgroundProcessThread::unk70 offset");
