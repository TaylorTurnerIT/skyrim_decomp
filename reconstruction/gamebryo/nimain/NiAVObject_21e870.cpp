// Source exposure: mixed (community headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x21e870 TraverseScenegraphGeometries<RemoveDecalsVisitor>
// Adapted bodies: none
#include "NiAVObject_21e870.h"

// Instantiates the geometry walk that removes the decals from every geometry in a subtree.
template BSVisitControl TraverseScenegraphGeometries<RemoveDecalsVisitor>(NiAVObject* object, RemoveDecalsVisitor& visitor);
