// Source exposure: mixed (community headers, symbol facts, pinned-image analysis).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image analysis
// NiGeometry, NiGeometry::~NiGeometry, NiGeometry::LoadBinary, NiGeometry::IsEqual, NiGeometry::ProcessClone: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) CRASHLOGGER_PDB(59818@2026.10.24) SYMBOLS(tesv-2013-map) SYMBOLS(fo4-pdb)
// NiGeometry::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// BSFixedString, NiProperty: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// _data, vertices, vertex, normal: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// spSkinInstance, spModelData, unk130: CRASHLOGGER_PDB(59818@2026.10.24)
// NiStreamLoadBinary: SYMBOLS(fo4-pdb)
// LoadLinkID, LoadFixedString, vftable, unk00, unk08, unk0C, unk10, unk12, unk18, unk28, unk30, unkB0, spProperties, Functionf0c250, Functionf0c340, TransformPointsFn, g_transformPoints, TransformVectorsFn, g_transformVectors: GUESS(low)
#pragma once

#include <cstdint>
#include "bscore/MemoryManager.h"
#include "gamebryo/nimain/NiObject.h"
#include "gamebryo/nimain/NiPointer_ef9cc0.h"
#include "gamebryo/nimain/NiTransform_f09600.h"
#include "gamebryo/nimain/NiStream_f06bd0.h"
#include "gamebryo/nimain/NiAVObject_f09600.h"
#include "gamebryo/nimain/NiGeometryData_ef9cc0.h"
#include "gamebryo/nimain/NiSkinInstance_f09600.h"

class BSFixedString
{
public:
	~BSFixedString();

	const char* _data{ nullptr };  // 00
};
static_assert(sizeof(BSFixedString) == 0x8, "BSFixedString size");

using TransformPointsFn = void (*)(std::uint16_t a_count, const NiPoint3* a_src, NiPoint3* a_dst, const NiTransform* a_transform);
extern TransformPointsFn g_transformPoints;

using TransformVectorsFn = void (*)(std::uint16_t a_count, const NiPoint3* a_src, NiPoint3* a_dst, const NiMatrix3* a_rotate);
extern TransformVectorsFn g_transformVectors;

template <class T>
void NiStreamLoadBinary(NiStream& a_stream, T& a_value)
{
	a_stream.iStr->binary_read(a_value);
}

class NiProperty : public NiObjectNET
{
};

class NiGeometry : public NiAVObject
{
public:
	NiGeometry();
	explicit NiGeometry(NiGeometryData* a_modelData);
	~NiGeometry() override;  // 00
	void LoadBinary(NiStream& a_stream) override;  // 18
	bool IsEqual(NiObject* a_object) override;  // 1C
	void ProcessClone(NiCloningProcess& a_cloning) override;  // 1D
	NiPoint3* Functionf0c250();
	NiPoint3* Functionf0c340();

	NiPointer<NiProperty>     spProperties[2];  // 110
	NiPointer<NiGeometryData> spModelData;      // 120
	NiPointer<NiSkinInstance> spSkinInstance;   // 128
	std::uint64_t             unk130;           // 130
};
static_assert(sizeof(NiGeometry) == 0x138, "NiGeometry size");
