// Source exposure: mixed (binary-analysis, community headers, sibling symbol data).
// Code origin: original reconstruction; dispatch steps follow the project unit EventSourceSendInl_01; names follow BSTEventSource.h
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSTEventSource, BSTEventSource::SendEvent: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTEventSource::SendEvent: CRASHLOGGER_PDB(59818@2026.10.24); lists 0x6db0e0 as an instantiation and names its event type
// BSTEventSource::SendEvent: SYMBOLS(fo4-pdb); lists each instantiation of this template method (there named Notify) as its own function
// CI hash: 0x6c0230 ?SendEvent@?$BSTEventSource@UEvent_6c0230@@@@QEAAXPEBUEvent_6c0230@@@Z
// CI hash: 0x6c0470 ?SendEvent@?$BSTEventSource@UEvent_6c0470@@@@QEAAXPEBUEvent_6c0470@@@Z
// CI hash: 0x6c7440 ?SendEvent@?$BSTEventSource@UEvent_6c7440@@@@QEAAXPEBUEvent_6c7440@@@Z
// CI hash: 0x6d0c70 ?SendEvent@?$BSTEventSource@UEvent_6d0c70@@@@QEAAXPEBUEvent_6d0c70@@@Z
// CI hash: 0x6d0eb0 ?SendEvent@?$BSTEventSource@UEvent_6d0eb0@@@@QEAAXPEBUEvent_6d0eb0@@@Z
// CI hash: 0x6d10f0 ?SendEvent@?$BSTEventSource@UEvent_6d10f0@@@@QEAAXPEBUEvent_6d10f0@@@Z
// CI hash: 0x6d1330 ?SendEvent@?$BSTEventSource@UEvent_6d1330@@@@QEAAXPEBUEvent_6d1330@@@Z
// CI hash: 0x6daea0 ?SendEvent@?$BSTEventSource@UEvent_6daea0@@@@QEAAXPEBUEvent_6daea0@@@Z
// CI hash: 0x6db0e0 ?SendEvent@?$BSTEventSource@UEvent@SpellsLearned@@@@QEAAXPEBUEvent@SpellsLearned@@@Z
// CI hash: 0x6db320 ?SendEvent@?$BSTEventSource@UEvent_6db320@@@@QEAAXPEBUEvent_6db320@@@Z
// CI hash: 0x71e7c0 ?SendEvent@?$BSTEventSource@UEvent_71e7c0@@@@QEAAXPEBUEvent_71e7c0@@@Z
// CI hash: 0x73b380 ?SendEvent@?$BSTEventSource@UEvent_73b380@@@@QEAAXPEBUEvent_73b380@@@Z
// CI hash: 0x73b5c0 ?SendEvent@?$BSTEventSource@UEvent_73b5c0@@@@QEAAXPEBUEvent_73b5c0@@@Z
// CI hash: 0x76b6d0 ?SendEvent@?$BSTEventSource@UEvent_76b6d0@@@@QEAAXPEBUEvent_76b6d0@@@Z
// CI hash: 0x76b910 ?SendEvent@?$BSTEventSource@UEvent_76b910@@@@QEAAXPEBUEvent_76b910@@@Z
// CI hash: 0x76bb50 ?SendEvent@?$BSTEventSource@UEvent_76bb50@@@@QEAAXPEBUEvent_76bb50@@@Z
// CI hash: 0x76bd90 ?SendEvent@?$BSTEventSource@UEvent_76bd90@@@@QEAAXPEBUEvent_76bd90@@@Z
// CI hash: 0x76bfd0 ?SendEvent@?$BSTEventSource@UEvent_76bfd0@@@@QEAAXPEBUEvent_76bfd0@@@Z
// CI hash: 0x76c210 ?SendEvent@?$BSTEventSource@UEvent_76c210@@@@QEAAXPEBUEvent_76c210@@@Z
// CI hash: 0x76c450 ?SendEvent@?$BSTEventSource@UEvent_76c450@@@@QEAAXPEBUEvent_76c450@@@Z
// CI hash: 0x76c690 ?SendEvent@?$BSTEventSource@UEvent_76c690@@@@QEAAXPEBUEvent_76c690@@@Z
// CI hash: 0x76c8d0 ?SendEvent@?$BSTEventSource@UEvent_76c8d0@@@@QEAAXPEBUEvent_76c8d0@@@Z
// CI hash: 0x76cb10 ?SendEvent@?$BSTEventSource@UEvent_76cb10@@@@QEAAXPEBUEvent_76cb10@@@Z
// CI hash: 0x76cd50 ?SendEvent@?$BSTEventSource@UEvent_76cd50@@@@QEAAXPEBUEvent_76cd50@@@Z
// CI hash: 0x76cf90 ?SendEvent@?$BSTEventSource@UEvent_76cf90@@@@QEAAXPEBUEvent_76cf90@@@Z
// CI hash: 0x76d1d0 ?SendEvent@?$BSTEventSource@UEvent_76d1d0@@@@QEAAXPEBUEvent_76d1d0@@@Z
// CI hash: 0x76d410 ?SendEvent@?$BSTEventSource@UEvent_76d410@@@@QEAAXPEBUEvent_76d410@@@Z
// CI hash: 0x76d650 ?SendEvent@?$BSTEventSource@UEvent_76d650@@@@QEAAXPEBUEvent_76d650@@@Z
// CI hash: 0x76db30 ?SendEvent@?$BSTEventSource@UEvent_76db30@@@@QEAAXPEBUEvent_76db30@@@Z
// CI hash: 0x76dd70 ?SendEvent@?$BSTEventSource@UEvent_76dd70@@@@QEAAXPEBUEvent_76dd70@@@Z
// CI hash: 0x76dfb0 ?SendEvent@?$BSTEventSource@UEvent_76dfb0@@@@QEAAXPEBUEvent_76dfb0@@@Z
// CI hash: 0x76e1f0 ?SendEvent@?$BSTEventSource@UEvent_76e1f0@@@@QEAAXPEBUEvent_76e1f0@@@Z
// CI hash: 0x76e430 ?SendEvent@?$BSTEventSource@UEvent_76e430@@@@QEAAXPEBUEvent_76e430@@@Z
// CI hash: 0x76e670 ?SendEvent@?$BSTEventSource@UEvent_76e670@@@@QEAAXPEBUEvent_76e670@@@Z
// CI hash: 0x7b4500 ?SendEvent@?$BSTEventSource@UEvent_7b4500@@@@QEAAXPEBUEvent_7b4500@@@Z
// CI hash: 0x7c3390 ?SendEvent@?$BSTEventSource@UEvent_7c3390@@@@QEAAXPEBUEvent_7c3390@@@Z
// CI hash: 0x805180 ?SendEvent@?$BSTEventSource@UEvent_805180@@@@QEAAXPEBUEvent_805180@@@Z
// CI hash: 0x9054c0 ?SendEvent@?$BSTEventSource@UEvent_9054c0@@@@QEAAXPEBUEvent_9054c0@@@Z
// CI hash: 0x908df0 ?SendEvent@?$BSTEventSource@UEvent_908df0@@@@QEAAXPEBUEvent_908df0@@@Z
// CI hash: 0x9151a0 ?SendEvent@?$BSTEventSource@UEvent_9151a0@@@@QEAAXPEBUEvent_9151a0@@@Z
// CI hash: 0x9153e0 ?SendEvent@?$BSTEventSource@UEvent_9153e0@@@@QEAAXPEBUEvent_9153e0@@@Z
// CI hash: 0x9242d0 ?SendEvent@?$BSTEventSource@UEvent_9242d0@@@@QEAAXPEBUEvent_9242d0@@@Z
// CI hash: 0x9468f0 ?SendEvent@?$BSTEventSource@UEvent_9468f0@@@@QEAAXPEBUEvent_9468f0@@@Z
// CI hash: 0x950960 ?SendEvent@?$BSTEventSource@UEvent_950960@@@@QEAAXPEBUEvent_950960@@@Z
// CI hash: 0x9742a0 ?SendEvent@?$BSTEventSource@UEvent_9742a0@@@@QEAAXPEBUEvent_9742a0@@@Z
// CI hash: 0x975900 ?SendEvent@?$BSTEventSource@UEvent_975900@@@@QEAAXPEBUEvent_975900@@@Z
// CI hash: 0x986520 ?SendEvent@?$BSTEventSource@UEvent_986520@@@@QEAAXPEBUEvent_986520@@@Z
// CI hash: 0xcdec60 ?SendEvent@?$BSTEventSource@UEvent_cdec60@@@@QEAAXPEBUEvent_cdec60@@@Z
// CI hash: 0xceb720 ?SendEvent@?$BSTEventSource@UEvent_ceb720@@@@QEAAXPEBUEvent_ceb720@@@Z
// CI hash: 0xed2640 ?SendEvent@?$BSTEventSource@UEvent_ed2640@@@@QEAAXPEBUEvent_ed2640@@@Z
// CI hash: 0xed2880 ?SendEvent@?$BSTEventSource@UEvent_ed2880@@@@QEAAXPEBUEvent_ed2880@@@Z
// CI hash: 0xed2ac0 ?SendEvent@?$BSTEventSource@UEvent_ed2ac0@@@@QEAAXPEBUEvent_ed2ac0@@@Z
// CI hash: 0x1596a30 ?SendEvent@?$BSTEventSource@UEvent_1596a30@@@@QEAAXPEBUEvent_1596a30@@@Z
// 0x6c0230 BSTEventSource<Event_6c0230>::SendEvent
// 0x6c0470 BSTEventSource<Event_6c0470>::SendEvent
// 0x6c7440 BSTEventSource<Event_6c7440>::SendEvent
// 0x6d0c70 BSTEventSource<Event_6d0c70>::SendEvent
// 0x6d0eb0 BSTEventSource<Event_6d0eb0>::SendEvent
// 0x6d10f0 BSTEventSource<Event_6d10f0>::SendEvent
// 0x6d1330 BSTEventSource<Event_6d1330>::SendEvent
// 0x6daea0 BSTEventSource<Event_6daea0>::SendEvent
// 0x6db0e0 BSTEventSource<SpellsLearned::Event>::SendEvent
// 0x6db320 BSTEventSource<Event_6db320>::SendEvent
// 0x71e7c0 BSTEventSource<Event_71e7c0>::SendEvent
// 0x73b380 BSTEventSource<Event_73b380>::SendEvent
// 0x73b5c0 BSTEventSource<Event_73b5c0>::SendEvent
// 0x76b6d0 BSTEventSource<Event_76b6d0>::SendEvent
// 0x76b910 BSTEventSource<Event_76b910>::SendEvent
// 0x76bb50 BSTEventSource<Event_76bb50>::SendEvent
// 0x76bd90 BSTEventSource<Event_76bd90>::SendEvent
// 0x76bfd0 BSTEventSource<Event_76bfd0>::SendEvent
// 0x76c210 BSTEventSource<Event_76c210>::SendEvent
// 0x76c450 BSTEventSource<Event_76c450>::SendEvent
// 0x76c690 BSTEventSource<Event_76c690>::SendEvent
// 0x76c8d0 BSTEventSource<Event_76c8d0>::SendEvent
// 0x76cb10 BSTEventSource<Event_76cb10>::SendEvent
// 0x76cd50 BSTEventSource<Event_76cd50>::SendEvent
// 0x76cf90 BSTEventSource<Event_76cf90>::SendEvent
// 0x76d1d0 BSTEventSource<Event_76d1d0>::SendEvent
// 0x76d410 BSTEventSource<Event_76d410>::SendEvent
// 0x76d650 BSTEventSource<Event_76d650>::SendEvent
// 0x76db30 BSTEventSource<Event_76db30>::SendEvent
// 0x76dd70 BSTEventSource<Event_76dd70>::SendEvent
// 0x76dfb0 BSTEventSource<Event_76dfb0>::SendEvent
// 0x76e1f0 BSTEventSource<Event_76e1f0>::SendEvent
// 0x76e430 BSTEventSource<Event_76e430>::SendEvent
// 0x76e670 BSTEventSource<Event_76e670>::SendEvent
// 0x7b4500 BSTEventSource<Event_7b4500>::SendEvent
// 0x7c3390 BSTEventSource<Event_7c3390>::SendEvent
// 0x805180 BSTEventSource<Event_805180>::SendEvent
// 0x9054c0 BSTEventSource<Event_9054c0>::SendEvent
// 0x908df0 BSTEventSource<Event_908df0>::SendEvent
// 0x9151a0 BSTEventSource<Event_9151a0>::SendEvent
// 0x9153e0 BSTEventSource<Event_9153e0>::SendEvent
// 0x9242d0 BSTEventSource<Event_9242d0>::SendEvent
// 0x9468f0 BSTEventSource<Event_9468f0>::SendEvent
// 0x950960 BSTEventSource<Event_950960>::SendEvent
// 0x9742a0 BSTEventSource<Event_9742a0>::SendEvent
// 0x975900 BSTEventSource<Event_975900>::SendEvent
// 0x986520 BSTEventSource<Event_986520>::SendEvent
// 0xcdec60 BSTEventSource<Event_cdec60>::SendEvent
// 0xceb720 BSTEventSource<Event_ceb720>::SendEvent
// 0xed2640 BSTEventSource<Event_ed2640>::SendEvent
// 0xed2880 BSTEventSource<Event_ed2880>::SendEvent
// 0xed2ac0 BSTEventSource<Event_ed2ac0>::SendEvent
// 0x1596a30 BSTEventSource<Event_1596a30>::SendEvent
// Adapted bodies: none in this file; BSTEventSource.h names the adapted ones.

#include "EventSourceSend_02.h"

template void BSTEventSource<Event_6c0230>::SendEvent(const Event_6c0230*);
template void BSTEventSource<Event_6c0470>::SendEvent(const Event_6c0470*);
template void BSTEventSource<Event_6c7440>::SendEvent(const Event_6c7440*);
template void BSTEventSource<Event_6d0c70>::SendEvent(const Event_6d0c70*);
template void BSTEventSource<Event_6d0eb0>::SendEvent(const Event_6d0eb0*);
template void BSTEventSource<Event_6d10f0>::SendEvent(const Event_6d10f0*);
template void BSTEventSource<Event_6d1330>::SendEvent(const Event_6d1330*);
template void BSTEventSource<Event_6daea0>::SendEvent(const Event_6daea0*);
template void BSTEventSource<SpellsLearned::Event>::SendEvent(const SpellsLearned::Event*);
template void BSTEventSource<Event_6db320>::SendEvent(const Event_6db320*);
template void BSTEventSource<Event_71e7c0>::SendEvent(const Event_71e7c0*);
template void BSTEventSource<Event_73b380>::SendEvent(const Event_73b380*);
template void BSTEventSource<Event_73b5c0>::SendEvent(const Event_73b5c0*);
template void BSTEventSource<Event_76b6d0>::SendEvent(const Event_76b6d0*);
template void BSTEventSource<Event_76b910>::SendEvent(const Event_76b910*);
template void BSTEventSource<Event_76bb50>::SendEvent(const Event_76bb50*);
template void BSTEventSource<Event_76bd90>::SendEvent(const Event_76bd90*);
template void BSTEventSource<Event_76bfd0>::SendEvent(const Event_76bfd0*);
template void BSTEventSource<Event_76c210>::SendEvent(const Event_76c210*);
template void BSTEventSource<Event_76c450>::SendEvent(const Event_76c450*);
template void BSTEventSource<Event_76c690>::SendEvent(const Event_76c690*);
template void BSTEventSource<Event_76c8d0>::SendEvent(const Event_76c8d0*);
template void BSTEventSource<Event_76cb10>::SendEvent(const Event_76cb10*);
template void BSTEventSource<Event_76cd50>::SendEvent(const Event_76cd50*);
template void BSTEventSource<Event_76cf90>::SendEvent(const Event_76cf90*);
template void BSTEventSource<Event_76d1d0>::SendEvent(const Event_76d1d0*);
template void BSTEventSource<Event_76d410>::SendEvent(const Event_76d410*);
template void BSTEventSource<Event_76d650>::SendEvent(const Event_76d650*);
template void BSTEventSource<Event_76db30>::SendEvent(const Event_76db30*);
template void BSTEventSource<Event_76dd70>::SendEvent(const Event_76dd70*);
template void BSTEventSource<Event_76dfb0>::SendEvent(const Event_76dfb0*);
template void BSTEventSource<Event_76e1f0>::SendEvent(const Event_76e1f0*);
template void BSTEventSource<Event_76e430>::SendEvent(const Event_76e430*);
template void BSTEventSource<Event_76e670>::SendEvent(const Event_76e670*);
template void BSTEventSource<Event_7b4500>::SendEvent(const Event_7b4500*);
template void BSTEventSource<Event_7c3390>::SendEvent(const Event_7c3390*);
template void BSTEventSource<Event_805180>::SendEvent(const Event_805180*);
template void BSTEventSource<Event_9054c0>::SendEvent(const Event_9054c0*);
template void BSTEventSource<Event_908df0>::SendEvent(const Event_908df0*);
template void BSTEventSource<Event_9151a0>::SendEvent(const Event_9151a0*);
template void BSTEventSource<Event_9153e0>::SendEvent(const Event_9153e0*);
template void BSTEventSource<Event_9242d0>::SendEvent(const Event_9242d0*);
template void BSTEventSource<Event_9468f0>::SendEvent(const Event_9468f0*);
template void BSTEventSource<Event_950960>::SendEvent(const Event_950960*);
template void BSTEventSource<Event_9742a0>::SendEvent(const Event_9742a0*);
template void BSTEventSource<Event_975900>::SendEvent(const Event_975900*);
template void BSTEventSource<Event_986520>::SendEvent(const Event_986520*);
template void BSTEventSource<Event_cdec60>::SendEvent(const Event_cdec60*);
template void BSTEventSource<Event_ceb720>::SendEvent(const Event_ceb720*);
template void BSTEventSource<Event_ed2640>::SendEvent(const Event_ed2640*);
template void BSTEventSource<Event_ed2880>::SendEvent(const Event_ed2880*);
template void BSTEventSource<Event_ed2ac0>::SendEvent(const Event_ed2ac0*);
template void BSTEventSource<Event_1596a30>::SendEvent(const Event_1596a30*);
