// Source exposure: mixed (community headers, symbol facts, pinned-image analysis).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image analysis
// Adapted bodies: none
// numEntries, entryValue, trailingValue, trailingFlag: GUESS(low)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xf0aa30 NiGeometry::LoadBinary
// 0xf0aec0 NiGeometry::IsEqual
// 0xf0af40 NiGeometry::~NiGeometry
// 0xf0b850 NiGeometry::ProcessClone
// 0xf0c250 NiGeometry::Functionf0c250
// 0xf0c340 NiGeometry::Functionf0c340
// 0xf0c430 NiGeometry::NiGeometry
// 0xf0c510 NiGeometry::NiGeometry
// 0xf0cab0 NiGeometry::dtor_deleting
// CI hash: 0xf0af40 ??1NiGeometry@@UEAA@XZ
// CI hash: 0xf0c430 ??0NiGeometry@@QEAA@XZ
// CI hash: 0xf0c510 ??0NiGeometry@@QEAA@PEAVNiGeometryData@@@Z
// CI hash: 0xf0cab0 ??_GNiGeometry@@UEAAPEAXI@Z
// CI hash: 0x321bb0 ??1?$NiPointer@VNiProperty@@@@QEAA@XZ

#include "NiGeometry_f0aa30.h"

// Reads geometry link IDs and further stream fields that NiGeometry does not store.
void NiGeometry::LoadBinary(NiStream& a_stream)
{
	NiAVObject::LoadBinary(a_stream);

	a_stream.LoadLinkID();
	a_stream.LoadLinkID();

	std::uint32_t numEntries = 0;
	NiStreamLoadBinary(a_stream, numEntries);
	for (std::uint32_t i = 0; i < numEntries; ++i) {
		BSFixedString name;
		a_stream.LoadFixedString(name);
		std::uint32_t entryValue;
		NiStreamLoadBinary(a_stream, entryValue);
	}

	std::uint32_t trailingValue;
	NiStreamLoadBinary(a_stream, trailingValue);
	std::uint8_t trailingFlag = 0;
	NiStreamLoadBinary(a_stream, trailingFlag);

	a_stream.LoadLinkID();
	a_stream.LoadLinkID();
}

// Compares two geometry objects including base attributes, skin instance, and model data.
bool NiGeometry::IsEqual(NiObject* a_object)
{
	auto* other = static_cast<NiGeometry*>(a_object);
	if (!NiAVObject::IsEqual(other)) {
		return false;
	}
	const bool otherNull = (other->spSkinInstance._ptr == nullptr);
	const bool thisNull = (spSkinInstance._ptr == nullptr);
	if (thisNull != otherNull) {
		return false;
	}
	if (spSkinInstance._ptr != nullptr && !spSkinInstance._ptr->IsEqual(other->spSkinInstance._ptr)) {
		return false;
	}
	return spModelData._ptr->IsEqual(other->spModelData._ptr);
}

// Releases the model data reference; the skin instance and property smart pointers are released by member destruction.
// spModelData reset: GUESS(low); an explicit reset in the destructor body, as in ordinary code.
NiGeometry::~NiGeometry()
{
	spModelData = nullptr;
}

// Updates cloned skin instance references or creates and processes a clone when absent.
void NiGeometry::ProcessClone(NiCloningProcess& a_cloning)
{
	NiAVObject::ProcessClone(a_cloning);

	NiObject* cloneObject = nullptr;
	a_cloning.GetClone(this, cloneObject);
	auto* clone = static_cast<NiGeometry*>(cloneObject);

	if (spSkinInstance) {
		NiObject* skinClone = nullptr;
		if (a_cloning.GetClone(spSkinInstance.get(), skinClone)) {
			clone->spSkinInstance = static_cast<NiSkinInstance*>(skinClone);
		} else {
			clone->spSkinInstance = static_cast<NiSkinInstance*>(spSkinInstance->CreateClone(a_cloning));
			spSkinInstance->ProcessClone(a_cloning);
		}
	}
}

// Allocates a world-space vertex array and transforms local model vertices by the world transform.
NiPoint3* NiGeometry::Functionf0c250()
{
	if (spModelData->vertices == 0) {
		return nullptr;
	}

	auto* out = new NiPoint3[spModelData->vertices];
	g_transformPoints(spModelData->vertices, spModelData->vertex, out, &world);
	return out;
}

// Allocates a world-space normal array and transforms local model normals by the world rotation.
NiPoint3* NiGeometry::Functionf0c340()
{
	if (spModelData->vertices == 0) {
		return nullptr;
	}

	auto* out = new NiPoint3[spModelData->vertices];
	g_transformVectors(spModelData->vertices, spModelData->normal, out, &world.rotate);
	return out;
}

// Initializes geometry smart pointers and clears the geometry flag bit after base construction.
NiGeometry::NiGeometry() :
	spModelData(nullptr),
	spSkinInstance(nullptr),
	unk130(0)
{
	spProperties[1] = nullptr;
	spProperties[0] = nullptr;
	flags109 &= static_cast<std::uint8_t>(~0x08u);
}

// Constructs geometry with an initial model data reference and clears the geometry flag bit.
NiGeometry::NiGeometry(NiGeometryData* a_modelData) :
	spModelData(a_modelData),
	spSkinInstance(nullptr),
	unk130(0)
{
	spProperties[1] = nullptr;
	spProperties[0] = nullptr;
	flags109 &= static_cast<std::uint8_t>(~0x08u);
}
