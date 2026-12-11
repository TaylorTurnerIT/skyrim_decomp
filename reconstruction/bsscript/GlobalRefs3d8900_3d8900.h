// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none known. HandledRef3d8900::DecRefCount follows, same shape, CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/B/BSHandleRefObject.cpp:12 (MIT); that body was not opened.
// GlobalRefs3d8900, GlobalRefs3d8900::Function3d8900, RefOwner3d8900, RefOwner3d8900::unk00, RefOwner3d8900::refBase, RefHandle3d8900, RefHandle3d8900::value, HandledRef3d8900, HandledRef3d8900::DecRefCount, HandledRef3d8900::DeleteThis, HandledRef3d8900::refCount, HandledRef3d8900::unk0C, FreeHandle1c7bb0, Function3df5c0, MakeHandle2f60c0, g_flag31e05a0, g_handle31e05b4, g_ref31e0778, g_invalidHandle219e55c: GUESS(low); the owner of this routine is unknown, so it is a static member of a placeholder class
#pragma once

#include <cstdint>
#include <intrin.h>

// Reference-counted object whose count lives in the low ten bits of a word shared with state flags.
struct HandledRef3d8900
{
    virtual ~HandledRef3d8900();
    virtual void DeleteThis();

    void DecRefCount()
    {
        // The count is interlocked: references cross threads and the last releaser deletes.
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    // volatile: the count is changed only by a locked add, from several threads
    volatile long refCount;
    std::uint32_t unk0C;
};

struct RefOwner3d8900
{
    std::uint8_t     unk00[0x20];
    HandledRef3d8900 refBase;
};
static_assert(sizeof(RefOwner3d8900) == 0x30, "RefOwner3d8900 size");

struct RefHandle3d8900
{
    std::uint32_t value;
};

extern void* g_flag31e05a0;
extern std::uint32_t g_handle31e05b4;
extern RefOwner3d8900* g_ref31e0778;
extern std::uint32_t g_invalidHandle219e55c;

RefHandle3d8900* MakeHandle2f60c0(RefOwner3d8900* a_owner, RefHandle3d8900* a_out);
void FreeHandle1c7bb0(RefHandle3d8900* a_handle);
void Function3df5c0(std::uint32_t* a_handle);

// Placeholder owner: the routine reads no object; it clears two global references.
class GlobalRefs3d8900
{
public:
    static void Function3d8900();
};
