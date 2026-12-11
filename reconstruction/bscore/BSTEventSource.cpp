// Source exposure: mixed (pinned executable and community declarations).
// Code origin: original destructor reconstruction using community layout declarations; the shape follows the project unit reconstruction/unmapped/represented/BSTEventSource.cpp.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xfc4040 BSTEventSource<Event_fc4040>::~BSTEventSource
// CI hash: 0xfc4040 ??1?$BSTEventSource@UEvent_fc4040@event_source_fc4040@@@event_source_fc4040@@QEAA@XZ
// Adapted bodies: none
#include "BSTEventSource.h"

namespace event_source_fc4040
{
    // Compared only as inlined into 0xfc4040. The compiler can also emit an out-of-line copy of this
    // destructor; no address line claims that copy and it is not compared.
    template <class T>
    BSTArray<T>::~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    template <class Event>
    BSTEventSource<Event>::~BSTEventSource() = default;

    template struct BSTEventSource<struct Event_fc4040>;
}
