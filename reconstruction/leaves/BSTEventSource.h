// Source exposure: mixed (binary-analysis, community headers, sibling symbol data).
// Code origin: original reconstruction; dispatch steps follow the project unit EventSourceSendInl_01; names follow the sources below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSTEventSource, SendEvent, sinks, pendingRegisters, pendingUnregisters, lock, notifying: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSEventNotifyControl, kContinue, kStop: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSAutoLock, pLock: SYMBOLS(fo4-pdb)
// BSTArrayHeapAllocator, QBuffer, pBuffer, iAllocSize, BSTArrayBase, QSize, QEmpty, iSize: SYMBOLS(fo4-pdb)
// BSTArray, operator[], MoveItems, RemoveFast, Add, Clear, BSTArrayIterator, BSMIN: SYMBOLS(fo4-pdb)
// ArrayEqualFunctor, Find, arArray, arValue, aiStartIndex, arFunctor, isize, iretIndex: SYMBOLS(fo4-pdb)
// begin, end: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// event_source_send, pCurrent: GUESS(low) STANDIN
// Adapted bodies: BSTArray::begin and BSTArray::end follow include/RE/B/BSTArray.h in CommonLibSSE-NG@b93280e (MIT). None other. The next line records a resemblance that the origin check requires; it is not reuse.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00600000_o2.cpp:40497 resembles BSMIN (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include "../bscore/BSSpinLock.h"
#include "../declarations/BSTEventSink.h"

enum class BSEventNotifyControl : int {
    kContinue = 0,
    kStop = 1,
};

namespace event_source_send {

// Holds a lock for the lifetime of the object.
template <class T>
class BSAutoLock {
public:
    // noexcept: the exception data of the compared callers needs a constructor that cannot throw, and taking a spin lock
    // only spins and yields. The accepted units EventSourceAddInl_01 and EventSourceSendInl_01 declare their lock acquire
    // noexcept for the same reason. The spelling is a guess: the original can be noexcept, throw() or __declspec(nothrow).
    explicit BSAutoLock(T& arLock) noexcept;
    ~BSAutoLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }

    T* pLock;
};

inline unsigned int BSMIN(unsigned int a, unsigned int b) {
    return a < b ? a : b;
}

// The array types below are local to this header: no shared header declares the members that SendEvent uses.
class BSTArrayHeapAllocator {
public:
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }

    void* pBuffer;
    unsigned int iAllocSize;
};

class BSTArrayBase {
public:
    unsigned int QSize() const { return iSize; }
    bool QEmpty() const { return iSize == 0; }
    void MoveItems(void* apBuffer, unsigned int aiTo, unsigned int aiFrom, unsigned int aiCount, unsigned int aiElementSize);

    unsigned int iSize;
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++() {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return arOther.pCurrent != pCurrent; }

    T* pCurrent;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(QBuffer())[aiIndex]; }
    BSTArrayIterator<T> begin() {
        return BSTArrayIterator<T>(QEmpty() ? nullptr : static_cast<T*>(QBuffer()));
    }
    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(QEmpty() ? nullptr : static_cast<T*>(QBuffer()) + QSize());
    }
    // Appends one element and returns its index.
    unsigned int Add(const T& arElement);
    // Removes elements by moving elements from the end into the gap.
    void RemoveFast(unsigned int aiIndex, unsigned int aiCount = 1) {
        const unsigned int imoveCount = BSMIN(QSize() - aiIndex - aiCount, aiCount);
        MoveItems(aiIndex, QSize() - imoveCount, imoveCount);
        iSize -= aiCount;
    }
    void Clear() {
        if (QBuffer()) {
            iSize = 0;
        }
    }

private:
    void MoveItems(unsigned int aiTo, unsigned int aiFrom, unsigned int aiCount) {
        BSTArrayBase::MoveItems(QBuffer(), aiTo, aiFrom, aiCount, sizeof(T));
    }
};

template <class T>
struct ArrayEqualFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft == arRight; }
};

// Returns the first index at or after aiStartIndex whose element equals arValue, or ~0u.
template <class T, class F>
inline unsigned int Find(const BSTArray<T>& arArray, const T& arValue, unsigned int aiStartIndex, const F& arFunctor) {
    unsigned int iretIndex = ~0u;
    const unsigned int isize = arArray.QSize();
    for (unsigned int i = aiStartIndex; i < isize && iretIndex == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            iretIndex = i;
        }
    }
    return iretIndex;
}

template <class T>
inline unsigned int Find(const BSTArray<T>& arArray, const T& arValue) {
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T>());
}

} // namespace event_source_send

template <class Event>
class BSTEventSource {
public:
    void SendEvent(const Event* a_event);

    event_source_send::BSTArray<BSTEventSink<Event>*> sinks;
    event_source_send::BSTArray<BSTEventSink<Event>*> pendingRegisters;
    event_source_send::BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};
static_assert(sizeof(BSTEventSource<void>) == 0x58, "event source size");

// Adds the pending sinks, passes the event to each sink until one stops it, then removes the sinks that are waiting to be removed.
template <class Event>
void BSTEventSource<Event>::SendEvent(const Event* a_event) {
    using namespace event_source_send;
    BSAutoLock<BSSpinLock> locker(lock);
    const bool wasNotifying = notifying;
    notifying = true;
    if (!wasNotifying && !pendingRegisters.QEmpty()) {
        for (BSTEventSink<Event>*& sink : pendingRegisters) {
            if (Find(sinks, sink) == ~0u) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    BSTArrayIterator<BSTEventSink<Event>*> it = sinks.begin();
    const BSTArrayIterator<BSTEventSink<Event>*> itEnd = sinks.end();
    BSEventNotifyControl result = BSEventNotifyControl::kContinue;
    for (; it != itEnd && result == BSEventNotifyControl::kContinue; ++it) {
        if (pendingUnregisters.QEmpty() || Find(pendingUnregisters, *it) == ~0u) {
            result = (*it)->ProcessEvent(a_event, this);
        }
    }
    notifying = wasNotifying;
    if (!wasNotifying && !pendingUnregisters.QEmpty()) {
        for (BSTEventSink<Event>*& sink : pendingUnregisters) {
            const unsigned int index = Find(sinks, sink);
            if (index != ~0u) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
}
