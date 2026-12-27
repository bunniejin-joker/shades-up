#pragma once
#include "lens64.h"
// Explicit subjects are resolved and checked in the wardrobe.
namespace shadePose {
bool enableScenePrimary(const Ped& subject,const Pair63& pair,const Rig64& rig);
bool observePartner(const Ped& subject,Frame& frame);
bool enablePartner(const Ped& subject,const Pair63& pair,const Rig64& rig);
void releasePartner();
bool known29(const Ped& subject,int actor,const Pair63& pair,Rig64& rig);
bool retain29(const Ped& subject,const Pair63& pair,const Rig64& rig,int role);
void forget29(int lead);
unsigned resetRequests29();
void report29();
unsigned long partnerCalls();
unsigned long partnerWrites();
}
