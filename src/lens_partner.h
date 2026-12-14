#pragma once
#include "lens64.h"
// Only the persistent second protagonist, resolved and checked in the wardrobe.
namespace shadePose {
bool observePartner(const Ped& subject,Frame& frame);
bool enablePartner(const Ped& subject,const Pair63& pair,const Rig64& rig);
void releasePartner();
unsigned long partnerCalls();
unsigned long partnerWrites();
}
