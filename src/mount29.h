#pragma once
#include <cstdint>
#include <cstddef>
// Darner 1.0.2.1. This is a read-only witness built by the script from
// the current wardrobe on the exact persistent actor. A pose job cannot
// discover a subject, resolve a handle, run a native or search the world.
// All volatile observations are bounded and fault-contained. We don't keep
// the pose buffer alive: it must come from this invocation of the animation job.
namespace mount29 {
struct Worn {
    uintptr_t ped=0, meta=0, def=0, block=0;
    uintptr_t poolCell=0, pool=0, poolBase=0, flags=0;
    uint32_t step=0, index=0, serial=0, ecs=0, item=0, cat=0, count=0, part=0;
    explicit operator bool() const { return item && def && ped && meta && ecs && block && count && part<count; }
};
template<class T> inline T field(uintptr_t x) {
    return *reinterpret_cast<volatile const T*>(x);
}
inline bool valid(uintptr_t p){ return p>=65536 && p<0x00007FFFFFF00000ull; }
// Mirrored from the Kerosene 1.0.2.1 readers. The pool generation and ECS
// protect against recycling one actor or skeleton for the other protagonist.
inline bool same(const Worn& s) noexcept {
    if(!s || s.count>512 || s.index>0x1ffff || !s.step || !valid(s.poolCell) ||
       !valid(s.pool)||!valid(s.poolBase)||!valid(s.flags)||!valid(s.ped)||
       !valid(s.meta)||!valid(s.block)||!valid(s.def))return false;
    __try {
        if(field<uintptr_t>(s.poolCell)!=s.pool ||
           field<uintptr_t>(s.pool)!=s.poolBase ||
           field<uint32_t>(s.pool+8)!=s.step ||
           field<uintptr_t>(s.pool+0x28)!=s.flags ||
           (field<uint32_t>(s.flags+4ull*s.index)&0xfffe0000u)!=s.serial ||
           field<uint32_t>(s.ped+0x9c)!=s.ecs ||
           field<uint32_t>(s.meta+0x160)!=s.count)return false;
        const auto entry=s.block+(s.part%3)*0x28ull;
        return field<uintptr_t>(s.meta+0x168+8ull*(s.part/3))==s.block &&
               field<uintptr_t>(entry)==s.def &&
               field<uint32_t>(s.def+0x50)==s.item &&
               field<uint32_t>(s.def+0x54)==s.cat;
    } __except(1){ return false; }
}
// No native calls here. Use the component data and pool the script has
// already resolved and tolerate a change in the middle of the read.
inline Worn capture(uintptr_t ped, uintptr_t meta, uintptr_t poolCell, uint32_t item, uintptr_t def) noexcept {
    Worn s{};
    if(!valid(ped)||!valid(meta)||!valid(def)||!valid(poolCell)||!item)return {};
    __try {
        s.ped=ped;s.meta=meta;s.poolCell=poolCell;s.item=item;s.def=def;
        s.pool=field<uintptr_t>(poolCell);
        if(!valid(s.pool))return {};
        s.poolBase=field<uintptr_t>(s.pool); s.step=field<uint32_t>(s.pool+8);
        s.flags=field<uintptr_t>(s.pool+0x28);
        if(!valid(s.flags)||!valid(s.poolBase)||s.poolBase>ped||!s.step||
           (ped-s.poolBase)/s.step>0x1ffff)return {};
        s.index=uint32_t((ped-s.poolBase)/s.step);
        s.serial=field<uint32_t>(s.flags+4ull*s.index)&0xfffe0000u;
        s.ecs=field<uint32_t>(ped+0x9c);s.count=field<uint32_t>(meta+0x160);
        if(!s.ecs||s.count>512)return {};
        for(s.part=0;s.part<s.count;++s.part){
            s.block=field<uintptr_t>(s.meta+0x168+8ull*(s.part/3));
            if(!valid(s.block))return {};
            if(field<uintptr_t>(s.block+(s.part%3)*0x28ull)!=def)continue;
            if(field<uint32_t>(def+0x50)!=item)return {};
            s.cat=field<uint32_t>(def+0x54);
            if(same(s))return s;
            return {};
        }
    } __except(1){return {};}
    return {};
}
inline bool fits(int lead,int head,int base,int root,int parent){
    return (lead==0&&head==220&&base==596&&root==302&&parent==301)||
           (lead==1&&head==218&&base==560&&root==290&&parent==289);
}
// An uninterrupted series of validated owner callbacks is allowed to last
// for the full duration of a photo. Losing both the script and owner jobs
// for 30 seconds requires script re-authorization, even on the same address.
inline bool fresh(uint64_t last,uint64_t now){return last && now>=last && now-last<=30000;}
}
