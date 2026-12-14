#pragma once
#include <cstdint>
// Slot 0 follows control. Slot 1 only holds the other protagonist's glasses.
// An unrelated skeleton or a conflicting binding must never receive a pose.
namespace lensSlots {
constexpr unsigned bit(int slot){return 1u<<slot;}
constexpr int owner(unsigned mask,uintptr_t object,uintptr_t a,uintptr_t b){
    if(!object)return -1;
    const bool first=(mask&1u)&&a==object, second=(mask&2u)&&b==object;
    return first==second?-1:(first?0:1);
}
}