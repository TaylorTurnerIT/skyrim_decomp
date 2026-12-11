// Source exposure: mixed (community declarations; a sibling decompilation file opened while drafting; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xee4f80 NiStream::Functionee4f80
// Adapted bodies: none known. The pointer's constructor, operator= and Release follows, same shape, CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiSmartPointer.h:17 (NiPointer::NiPointer), include/RE/N/NiSmartPointer.h:78 (NiPointer::operator=), src/RE/N/NiRefObject.cpp:28 (NiRefObject::DecRefCount), src/RE/N/NiRefObject.cpp:22 (NiRefObject::IncRefCount) (MIT); those bodies were not opened.
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/gamebryo2.2/corelibs/nimain/nitlargearray.inl:60 (line 60 is the first line of that file's set-at helper, a member function whose body ends at line 78; it has the same branch shape as NiObjectTable::SetAt; the file was opened while drafting, after that branch structure was already written; nothing was adapted from it; CC0-1.0)
#include "NiStream_ee4f80.h"

void NiStream::Functionee4f80(NiRefObject* a_object)
{
    objects.SetAt(loadedCount, a_object);
}
