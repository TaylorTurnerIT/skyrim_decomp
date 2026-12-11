// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xee4140 NiStream::Save3
// Adapted bodies: none
#include "NiStream_ee4140.h"

bool NiStream::Save3(const char* a_path)
{
    strcpy_s(inputFilePath, sizeof(inputFilePath), a_path);
    Functionead760(inputFilePath);
    StoreFilePath(inputFilePath);

    NiBinaryStream* file = Functioneaf3c0(inputFilePath, 1, 0x8000);
    if (file) {
        if (file->IsValid()) {
            const bool saved = Save1(file);
            delete file;
            return saved;
        }
        delete file;
    }
    return false;
}
