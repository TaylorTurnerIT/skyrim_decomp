// Source exposure: mixed (binary-analysis, CrashLogger PDB names).
// Code origin: original reconstruction; declarations of the event types of one set of instantiations
// EventSourceSend_01: GUESS(low) STANDIN; marker type for one set of event dispatch instantiations
// Event_1d6b10, Event_1da520, Event_1eef20, Event_2411a0, Event_241620, Event_24aa30: GUESS(low) STANDIN; opaque event types
// Event_280990, Event_285ab0, Event_28e820, Event_29d060, Event_2fa750, Event_2fa990, Event_2fae10: GUESS(low) STANDIN; opaque event types
// Event_2fb050, Event_2fb290, Event_2fb4d0, Event_31be40, Event_384ef0, Event_38ef00, Event_3985e0, Event_39c100: GUESS(low) STANDIN; opaque event types
// Event_3aa810, Event_3ad4e0, Event_3ae2b0, Event_3ccba0, Event_3dfa20, Event_3dfc60, Event_3e24e0, Event_3e2720: GUESS(low) STANDIN; opaque event types
// Event_3f4800, Event_409000, Event_409240, Event_409480, Event_4096c0, Event_564b70, Event_5bedc0, Event_5c2d10: GUESS(low) STANDIN; opaque event types
// Event_5d4e30, Event_5d61c0, Event_62f530, Event_646e80, Event_6629f0, Event_6bedf0, Event_6bf030, Event_6bf270: GUESS(low) STANDIN; opaque event types
// Event_6bf4b0, Event_6bf6f0, Event_6bf930, Event_6bfb70, Event_6bfdb0, Event_6bfff0: GUESS(low) STANDIN; opaque event types
// TESContainerChangedEvent, TESUniqueIDChangeEvent, TESActorLocationChangeEvent: CRASHLOGGER_PDB(59818@2026.10.24); each names the event type of one instantiation
#pragma once

#include "BSTEventSource.h"

struct EventSourceSend_01 {};

// Event types that the CrashLogger names give.
struct TESContainerChangedEvent;
struct TESUniqueIDChangeEvent;
struct TESActorLocationChangeEvent;

// One opaque event type for each other instantiation.
struct Event_1d6b10;
struct Event_1da520;
struct Event_1eef20;
struct Event_2411a0;
struct Event_241620;
struct Event_24aa30;
struct Event_280990;
struct Event_285ab0;
struct Event_28e820;
struct Event_29d060;
struct Event_2fa750;
struct Event_2fa990;
struct Event_2fae10;
struct Event_2fb050;
struct Event_2fb290;
struct Event_2fb4d0;
struct Event_31be40;
struct Event_384ef0;
struct Event_38ef00;
struct Event_3985e0;
struct Event_39c100;
struct Event_3aa810;
struct Event_3ad4e0;
struct Event_3ae2b0;
struct Event_3ccba0;
struct Event_3dfa20;
struct Event_3dfc60;
struct Event_3e24e0;
struct Event_3e2720;
struct Event_3f4800;
struct Event_409000;
struct Event_409240;
struct Event_409480;
struct Event_4096c0;
struct Event_564b70;
struct Event_5bedc0;
struct Event_5c2d10;
struct Event_5d4e30;
struct Event_5d61c0;
struct Event_62f530;
struct Event_646e80;
struct Event_6629f0;
struct Event_6bedf0;
struct Event_6bf030;
struct Event_6bf270;
struct Event_6bf4b0;
struct Event_6bf6f0;
struct Event_6bf930;
struct Event_6bfb70;
struct Event_6bfdb0;
struct Event_6bfff0;
