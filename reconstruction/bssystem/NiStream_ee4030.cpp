// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xee4030 NiStream::Load3
// Adapted bodies: none
#include "NiStream_ee4030.h"

bool NiStream::Load3(const char* a_path)
{
    strcpy_s(inputFilePath, sizeof(inputFilePath), a_path);
    Functionead760(inputFilePath);
    StoreFilePath(inputFilePath);

    NiFileOwner owner(Functioneaf3c0(inputFilePath, 0, 0x8000));
    bool loaded = false;
    if (owner.file && owner.file->IsValid()) {
        loaded = Load1(owner.file);
    } else {
        lastError = 1;
        strcpy_s(lastErrorMessage, sizeof(lastErrorMessage), g_openFailText1a474d0);
    }
    return loaded;
}
