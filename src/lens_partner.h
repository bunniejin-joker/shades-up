#pragma once
#include "lens64.h"
// Explicit subjects are resolved and checked in the wardrobe.
namespace shadePose {
bool enableScenePrimary(const Ped& subject,const Pair63& pair,const Rig64& rig);
bool observePartner(const Ped& subject,Frame& frame);
bool enablePartner(const Ped& subject,const Pair63& pair,const Rig64& rig);
void releasePartner();
unsigned long partnerCalls();
unsigned long partnerWrites();
}
