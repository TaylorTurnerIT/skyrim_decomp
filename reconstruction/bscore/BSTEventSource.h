// Source exposure: mixed (pinned executable and community declarations).
// Code origin: original destructor reconstruction using community layout declarations; the shape follows the project unit reconstruction/unmapped/represented/BSTEventSource.cpp.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSTArray, BSTArrayBase, BSTArrayHeapAllocator, BSTEventSource, BSTEventSink, size, data, capacity, sinks, pendingRegisters, pendingUnregisters, lock, notifying: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Event_fc4040, Deallocate: GUESS(low) STANDIN; the event type and ownership of this specialization
#pragma once

#include "BSSpinLock.h"

namespace event_source_fc4040
{
    struct BSTArrayBase
    {
        unsigned size;
        ~BSTArrayBase();
    };

    struct BSTArrayHeapAllocator
    {
        void* data;
        unsigned capacity;
        ~BSTArrayHeapAllocator();
        void Deallocate();
    };

    template <class T>
    struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
    {
        ~BSTArray();
    };

    template <class Event>
    struct BSTEventSink;

    template <class Event>
    struct BSTEventSource
    {
        using SinkArray = BSTArray<BSTEventSink<Event>*>;
        SinkArray sinks;
        SinkArray pendingRegisters;
        SinkArray pendingUnregisters;
        BSSpinLock lock;
        bool notifying;
        ~BSTEventSource();
    };

    static_assert(sizeof(BSTEventSource<void>) == 0x58, "event source size");
}
