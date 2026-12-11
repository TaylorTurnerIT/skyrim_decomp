// Source exposure: mixed (community headers; CrashLogger PDB names; symbol files; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// QueuedTree, QueuedTree::QueuedTree, QueuedTree::AddTreeToManager: CRASHLOGGER_PDB(59818@2026.10.24)
// BSTreeManager, BSTreeManager::QInstance: SYMBOLS(fo4-pdb) STANDIN
// NiAVObject, NiRTTI, GetRTTI: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// g_treeManager, g_instance, g_bsTreeNodeRTTI, g_niNodeRTTI, AddTreeNode, AddNode, Unk_00, Unk_01: GUESS(low)
#pragma once

#include "bssystem/QueuedReference.h"

class NiRTTI;

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class NiAVObject
{
public:
    virtual void          Unk_00();
    virtual void          Unk_01();
    virtual const NiRTTI* GetRTTI() const;  // 02
};

class BSTreeManager
{
public:
    static BSTreeManager* QInstance() { return g_instance; }

    void AddTreeNode(NiAVObject* a_node);
    bool AddNode(NiAVObject* a_node);

    static BSTreeManager* g_instance;
};

extern const NiRTTI g_bsTreeNodeRTTI;
extern const NiRTTI g_niNodeRTTI;

class QueuedTree : public QueuedReference
{
public:
    QueuedTree(BSPointerHandle<TESObjectREFR> a_ref, std::uint32_t a_priority);
    ~QueuedTree() override;

    void AddTreeToManager(NiAVObject* a_3d);
};
