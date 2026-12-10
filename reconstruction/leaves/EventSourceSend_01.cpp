// Source exposure: mixed (binary-analysis, community headers, sibling symbol data).
// Code origin: original reconstruction; dispatch steps follow the project unit EventSourceSendInl_01; names follow BSTEventSource.h
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSTEventSource, BSTEventSource::SendEvent: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTEventSource::SendEvent: CRASHLOGGER_PDB(59818@2026.10.24); lists 0x2413e0, 0x241860, 0x2fabd0 as instantiations and names their event types
// BSTEventSource::SendEvent: SYMBOLS(fo4-pdb); lists each instantiation of this template method (there named Notify) as its own function
// CI hash: 0x1d6b10 ?SendEvent@?$BSTEventSource@UEvent_1d6b10@@@@QEAAXPEBUEvent_1d6b10@@@Z
// CI hash: 0x1da520 ?SendEvent@?$BSTEventSource@UEvent_1da520@@@@QEAAXPEBUEvent_1da520@@@Z
// CI hash: 0x1eef20 ?SendEvent@?$BSTEventSource@UEvent_1eef20@@@@QEAAXPEBUEvent_1eef20@@@Z
// CI hash: 0x2411a0 ?SendEvent@?$BSTEventSource@UEvent_2411a0@@@@QEAAXPEBUEvent_2411a0@@@Z
// CI hash: 0x2413e0 ?SendEvent@?$BSTEventSource@UTESContainerChangedEvent@@@@QEAAXPEBUTESContainerChangedEvent@@@Z
// CI hash: 0x241620 ?SendEvent@?$BSTEventSource@UEvent_241620@@@@QEAAXPEBUEvent_241620@@@Z
// CI hash: 0x241860 ?SendEvent@?$BSTEventSource@UTESUniqueIDChangeEvent@@@@QEAAXPEBUTESUniqueIDChangeEvent@@@Z
// CI hash: 0x24aa30 ?SendEvent@?$BSTEventSource@UEvent_24aa30@@@@QEAAXPEBUEvent_24aa30@@@Z
// CI hash: 0x280990 ?SendEvent@?$BSTEventSource@UEvent_280990@@@@QEAAXPEBUEvent_280990@@@Z
// CI hash: 0x285ab0 ?SendEvent@?$BSTEventSource@UEvent_285ab0@@@@QEAAXPEBUEvent_285ab0@@@Z
// CI hash: 0x28e820 ?SendEvent@?$BSTEventSource@UEvent_28e820@@@@QEAAXPEBUEvent_28e820@@@Z
// CI hash: 0x29d060 ?SendEvent@?$BSTEventSource@UEvent_29d060@@@@QEAAXPEBUEvent_29d060@@@Z
// CI hash: 0x2fa750 ?SendEvent@?$BSTEventSource@UEvent_2fa750@@@@QEAAXPEBUEvent_2fa750@@@Z
// CI hash: 0x2fa990 ?SendEvent@?$BSTEventSource@UEvent_2fa990@@@@QEAAXPEBUEvent_2fa990@@@Z
// CI hash: 0x2fabd0 ?SendEvent@?$BSTEventSource@UTESActorLocationChangeEvent@@@@QEAAXPEBUTESActorLocationChangeEvent@@@Z
// CI hash: 0x2fae10 ?SendEvent@?$BSTEventSource@UEvent_2fae10@@@@QEAAXPEBUEvent_2fae10@@@Z
// CI hash: 0x2fb050 ?SendEvent@?$BSTEventSource@UEvent_2fb050@@@@QEAAXPEBUEvent_2fb050@@@Z
// CI hash: 0x2fb290 ?SendEvent@?$BSTEventSource@UEvent_2fb290@@@@QEAAXPEBUEvent_2fb290@@@Z
// CI hash: 0x2fb4d0 ?SendEvent@?$BSTEventSource@UEvent_2fb4d0@@@@QEAAXPEBUEvent_2fb4d0@@@Z
// CI hash: 0x31be40 ?SendEvent@?$BSTEventSource@UEvent_31be40@@@@QEAAXPEBUEvent_31be40@@@Z
// CI hash: 0x384ef0 ?SendEvent@?$BSTEventSource@UEvent_384ef0@@@@QEAAXPEBUEvent_384ef0@@@Z
// CI hash: 0x38ef00 ?SendEvent@?$BSTEventSource@UEvent_38ef00@@@@QEAAXPEBUEvent_38ef00@@@Z
// CI hash: 0x3985e0 ?SendEvent@?$BSTEventSource@UEvent_3985e0@@@@QEAAXPEBUEvent_3985e0@@@Z
// CI hash: 0x39c100 ?SendEvent@?$BSTEventSource@UEvent_39c100@@@@QEAAXPEBUEvent_39c100@@@Z
// CI hash: 0x3aa810 ?SendEvent@?$BSTEventSource@UEvent_3aa810@@@@QEAAXPEBUEvent_3aa810@@@Z
// CI hash: 0x3ad4e0 ?SendEvent@?$BSTEventSource@UEvent_3ad4e0@@@@QEAAXPEBUEvent_3ad4e0@@@Z
// CI hash: 0x3ae2b0 ?SendEvent@?$BSTEventSource@UEvent_3ae2b0@@@@QEAAXPEBUEvent_3ae2b0@@@Z
// CI hash: 0x3ccba0 ?SendEvent@?$BSTEventSource@UEvent_3ccba0@@@@QEAAXPEBUEvent_3ccba0@@@Z
// CI hash: 0x3dfa20 ?SendEvent@?$BSTEventSource@UEvent_3dfa20@@@@QEAAXPEBUEvent_3dfa20@@@Z
// CI hash: 0x3dfc60 ?SendEvent@?$BSTEventSource@UEvent_3dfc60@@@@QEAAXPEBUEvent_3dfc60@@@Z
// CI hash: 0x3e24e0 ?SendEvent@?$BSTEventSource@UEvent_3e24e0@@@@QEAAXPEBUEvent_3e24e0@@@Z
// CI hash: 0x3e2720 ?SendEvent@?$BSTEventSource@UEvent_3e2720@@@@QEAAXPEBUEvent_3e2720@@@Z
// CI hash: 0x3f4800 ?SendEvent@?$BSTEventSource@UEvent_3f4800@@@@QEAAXPEBUEvent_3f4800@@@Z
// CI hash: 0x409000 ?SendEvent@?$BSTEventSource@UEvent_409000@@@@QEAAXPEBUEvent_409000@@@Z
// CI hash: 0x409240 ?SendEvent@?$BSTEventSource@UEvent_409240@@@@QEAAXPEBUEvent_409240@@@Z
// CI hash: 0x409480 ?SendEvent@?$BSTEventSource@UEvent_409480@@@@QEAAXPEBUEvent_409480@@@Z
// CI hash: 0x4096c0 ?SendEvent@?$BSTEventSource@UEvent_4096c0@@@@QEAAXPEBUEvent_4096c0@@@Z
// CI hash: 0x564b70 ?SendEvent@?$BSTEventSource@UEvent_564b70@@@@QEAAXPEBUEvent_564b70@@@Z
// CI hash: 0x5bedc0 ?SendEvent@?$BSTEventSource@UEvent_5bedc0@@@@QEAAXPEBUEvent_5bedc0@@@Z
// CI hash: 0x5c2d10 ?SendEvent@?$BSTEventSource@UEvent_5c2d10@@@@QEAAXPEBUEvent_5c2d10@@@Z
// CI hash: 0x5d4e30 ?SendEvent@?$BSTEventSource@UEvent_5d4e30@@@@QEAAXPEBUEvent_5d4e30@@@Z
// CI hash: 0x5d61c0 ?SendEvent@?$BSTEventSource@UEvent_5d61c0@@@@QEAAXPEBUEvent_5d61c0@@@Z
// CI hash: 0x62f530 ?SendEvent@?$BSTEventSource@UEvent_62f530@@@@QEAAXPEBUEvent_62f530@@@Z
// CI hash: 0x646e80 ?SendEvent@?$BSTEventSource@UEvent_646e80@@@@QEAAXPEBUEvent_646e80@@@Z
// CI hash: 0x6629f0 ?SendEvent@?$BSTEventSource@UEvent_6629f0@@@@QEAAXPEBUEvent_6629f0@@@Z
// CI hash: 0x6bedf0 ?SendEvent@?$BSTEventSource@UEvent_6bedf0@@@@QEAAXPEBUEvent_6bedf0@@@Z
// CI hash: 0x6bf030 ?SendEvent@?$BSTEventSource@UEvent_6bf030@@@@QEAAXPEBUEvent_6bf030@@@Z
// CI hash: 0x6bf270 ?SendEvent@?$BSTEventSource@UEvent_6bf270@@@@QEAAXPEBUEvent_6bf270@@@Z
// CI hash: 0x6bf4b0 ?SendEvent@?$BSTEventSource@UEvent_6bf4b0@@@@QEAAXPEBUEvent_6bf4b0@@@Z
// CI hash: 0x6bf6f0 ?SendEvent@?$BSTEventSource@UEvent_6bf6f0@@@@QEAAXPEBUEvent_6bf6f0@@@Z
// CI hash: 0x6bf930 ?SendEvent@?$BSTEventSource@UEvent_6bf930@@@@QEAAXPEBUEvent_6bf930@@@Z
// CI hash: 0x6bfb70 ?SendEvent@?$BSTEventSource@UEvent_6bfb70@@@@QEAAXPEBUEvent_6bfb70@@@Z
// CI hash: 0x6bfdb0 ?SendEvent@?$BSTEventSource@UEvent_6bfdb0@@@@QEAAXPEBUEvent_6bfdb0@@@Z
// CI hash: 0x6bfff0 ?SendEvent@?$BSTEventSource@UEvent_6bfff0@@@@QEAAXPEBUEvent_6bfff0@@@Z
// 0x1d6b10 BSTEventSource<Event_1d6b10>::SendEvent
// 0x1da520 BSTEventSource<Event_1da520>::SendEvent
// 0x1eef20 BSTEventSource<Event_1eef20>::SendEvent
// 0x2411a0 BSTEventSource<Event_2411a0>::SendEvent
// 0x2413e0 BSTEventSource<TESContainerChangedEvent>::SendEvent
// 0x241620 BSTEventSource<Event_241620>::SendEvent
// 0x241860 BSTEventSource<TESUniqueIDChangeEvent>::SendEvent
// 0x24aa30 BSTEventSource<Event_24aa30>::SendEvent
// 0x280990 BSTEventSource<Event_280990>::SendEvent
// 0x285ab0 BSTEventSource<Event_285ab0>::SendEvent
// 0x28e820 BSTEventSource<Event_28e820>::SendEvent
// 0x29d060 BSTEventSource<Event_29d060>::SendEvent
// 0x2fa750 BSTEventSource<Event_2fa750>::SendEvent
// 0x2fa990 BSTEventSource<Event_2fa990>::SendEvent
// 0x2fabd0 BSTEventSource<TESActorLocationChangeEvent>::SendEvent
// 0x2fae10 BSTEventSource<Event_2fae10>::SendEvent
// 0x2fb050 BSTEventSource<Event_2fb050>::SendEvent
// 0x2fb290 BSTEventSource<Event_2fb290>::SendEvent
// 0x2fb4d0 BSTEventSource<Event_2fb4d0>::SendEvent
// 0x31be40 BSTEventSource<Event_31be40>::SendEvent
// 0x384ef0 BSTEventSource<Event_384ef0>::SendEvent
// 0x38ef00 BSTEventSource<Event_38ef00>::SendEvent
// 0x3985e0 BSTEventSource<Event_3985e0>::SendEvent
// 0x39c100 BSTEventSource<Event_39c100>::SendEvent
// 0x3aa810 BSTEventSource<Event_3aa810>::SendEvent
// 0x3ad4e0 BSTEventSource<Event_3ad4e0>::SendEvent
// 0x3ae2b0 BSTEventSource<Event_3ae2b0>::SendEvent
// 0x3ccba0 BSTEventSource<Event_3ccba0>::SendEvent
// 0x3dfa20 BSTEventSource<Event_3dfa20>::SendEvent
// 0x3dfc60 BSTEventSource<Event_3dfc60>::SendEvent
// 0x3e24e0 BSTEventSource<Event_3e24e0>::SendEvent
// 0x3e2720 BSTEventSource<Event_3e2720>::SendEvent
// 0x3f4800 BSTEventSource<Event_3f4800>::SendEvent
// 0x409000 BSTEventSource<Event_409000>::SendEvent
// 0x409240 BSTEventSource<Event_409240>::SendEvent
// 0x409480 BSTEventSource<Event_409480>::SendEvent
// 0x4096c0 BSTEventSource<Event_4096c0>::SendEvent
// 0x564b70 BSTEventSource<Event_564b70>::SendEvent
// 0x5bedc0 BSTEventSource<Event_5bedc0>::SendEvent
// 0x5c2d10 BSTEventSource<Event_5c2d10>::SendEvent
// 0x5d4e30 BSTEventSource<Event_5d4e30>::SendEvent
// 0x5d61c0 BSTEventSource<Event_5d61c0>::SendEvent
// 0x62f530 BSTEventSource<Event_62f530>::SendEvent
// 0x646e80 BSTEventSource<Event_646e80>::SendEvent
// 0x6629f0 BSTEventSource<Event_6629f0>::SendEvent
// 0x6bedf0 BSTEventSource<Event_6bedf0>::SendEvent
// 0x6bf030 BSTEventSource<Event_6bf030>::SendEvent
// 0x6bf270 BSTEventSource<Event_6bf270>::SendEvent
// 0x6bf4b0 BSTEventSource<Event_6bf4b0>::SendEvent
// 0x6bf6f0 BSTEventSource<Event_6bf6f0>::SendEvent
// 0x6bf930 BSTEventSource<Event_6bf930>::SendEvent
// 0x6bfb70 BSTEventSource<Event_6bfb70>::SendEvent
// 0x6bfdb0 BSTEventSource<Event_6bfdb0>::SendEvent
// 0x6bfff0 BSTEventSource<Event_6bfff0>::SendEvent
// Adapted bodies: none in this file; BSTEventSource.h names the adapted ones.

#include "EventSourceSend_01.h"

template void BSTEventSource<Event_1d6b10>::SendEvent(const Event_1d6b10*);
template void BSTEventSource<Event_1da520>::SendEvent(const Event_1da520*);
template void BSTEventSource<Event_1eef20>::SendEvent(const Event_1eef20*);
template void BSTEventSource<Event_2411a0>::SendEvent(const Event_2411a0*);
template void BSTEventSource<TESContainerChangedEvent>::SendEvent(const TESContainerChangedEvent*);
template void BSTEventSource<Event_241620>::SendEvent(const Event_241620*);
template void BSTEventSource<TESUniqueIDChangeEvent>::SendEvent(const TESUniqueIDChangeEvent*);
template void BSTEventSource<Event_24aa30>::SendEvent(const Event_24aa30*);
template void BSTEventSource<Event_280990>::SendEvent(const Event_280990*);
template void BSTEventSource<Event_285ab0>::SendEvent(const Event_285ab0*);
template void BSTEventSource<Event_28e820>::SendEvent(const Event_28e820*);
template void BSTEventSource<Event_29d060>::SendEvent(const Event_29d060*);
template void BSTEventSource<Event_2fa750>::SendEvent(const Event_2fa750*);
template void BSTEventSource<Event_2fa990>::SendEvent(const Event_2fa990*);
template void BSTEventSource<TESActorLocationChangeEvent>::SendEvent(const TESActorLocationChangeEvent*);
template void BSTEventSource<Event_2fae10>::SendEvent(const Event_2fae10*);
template void BSTEventSource<Event_2fb050>::SendEvent(const Event_2fb050*);
template void BSTEventSource<Event_2fb290>::SendEvent(const Event_2fb290*);
template void BSTEventSource<Event_2fb4d0>::SendEvent(const Event_2fb4d0*);
template void BSTEventSource<Event_31be40>::SendEvent(const Event_31be40*);
template void BSTEventSource<Event_384ef0>::SendEvent(const Event_384ef0*);
template void BSTEventSource<Event_38ef00>::SendEvent(const Event_38ef00*);
template void BSTEventSource<Event_3985e0>::SendEvent(const Event_3985e0*);
template void BSTEventSource<Event_39c100>::SendEvent(const Event_39c100*);
template void BSTEventSource<Event_3aa810>::SendEvent(const Event_3aa810*);
template void BSTEventSource<Event_3ad4e0>::SendEvent(const Event_3ad4e0*);
template void BSTEventSource<Event_3ae2b0>::SendEvent(const Event_3ae2b0*);
template void BSTEventSource<Event_3ccba0>::SendEvent(const Event_3ccba0*);
template void BSTEventSource<Event_3dfa20>::SendEvent(const Event_3dfa20*);
template void BSTEventSource<Event_3dfc60>::SendEvent(const Event_3dfc60*);
template void BSTEventSource<Event_3e24e0>::SendEvent(const Event_3e24e0*);
template void BSTEventSource<Event_3e2720>::SendEvent(const Event_3e2720*);
template void BSTEventSource<Event_3f4800>::SendEvent(const Event_3f4800*);
template void BSTEventSource<Event_409000>::SendEvent(const Event_409000*);
template void BSTEventSource<Event_409240>::SendEvent(const Event_409240*);
template void BSTEventSource<Event_409480>::SendEvent(const Event_409480*);
template void BSTEventSource<Event_4096c0>::SendEvent(const Event_4096c0*);
template void BSTEventSource<Event_564b70>::SendEvent(const Event_564b70*);
template void BSTEventSource<Event_5bedc0>::SendEvent(const Event_5bedc0*);
template void BSTEventSource<Event_5c2d10>::SendEvent(const Event_5c2d10*);
template void BSTEventSource<Event_5d4e30>::SendEvent(const Event_5d4e30*);
template void BSTEventSource<Event_5d61c0>::SendEvent(const Event_5d61c0*);
template void BSTEventSource<Event_62f530>::SendEvent(const Event_62f530*);
template void BSTEventSource<Event_646e80>::SendEvent(const Event_646e80*);
template void BSTEventSource<Event_6629f0>::SendEvent(const Event_6629f0*);
template void BSTEventSource<Event_6bedf0>::SendEvent(const Event_6bedf0*);
template void BSTEventSource<Event_6bf030>::SendEvent(const Event_6bf030*);
template void BSTEventSource<Event_6bf270>::SendEvent(const Event_6bf270*);
template void BSTEventSource<Event_6bf4b0>::SendEvent(const Event_6bf4b0*);
template void BSTEventSource<Event_6bf6f0>::SendEvent(const Event_6bf6f0*);
template void BSTEventSource<Event_6bf930>::SendEvent(const Event_6bf930*);
template void BSTEventSource<Event_6bfb70>::SendEvent(const Event_6bfb70*);
template void BSTEventSource<Event_6bfdb0>::SendEvent(const Event_6bfdb0*);
template void BSTEventSource<Event_6bfff0>::SendEvent(const Event_6bfff0*);
