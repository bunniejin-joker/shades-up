#pragma once
#include <windows.h>
#include <atomic>
#include <cstdint>
#include <cwchar>

// VISE and ViceHook schedule game scripts differently. VISE can still sample
// the world clock in the paused camera. Only opaque entity IDs, state bits
// and monotonic timestamps pass between the two plugins. No pointers or code.
namespace photoClock {
using U=uint64_t;
struct Id {
    U a=0,b=0;
    bool valid() const {return a!=0||b!=0;}
    bool operator==(const Id& that) const {return a==that.a&&b==that.b;}
};
struct Pulse {U at=0,since=0;Id player{},partner{};bool scene=false;};
constexpr U interval=350, stale=210, settle=65;
struct Clock {
    U last=0,first=0;
    uint32_t sample=0;
    void clear(){last=first=0;}
    bool stopped(U now,uint32_t game){
        if(!last||now<last||now-last>stale||sample!=game){
            sample=game;first=last=now;return false;
        }
        last=now;
        return now-first>=settle;
    }
};
// Only a continuously observed pause which began during this exact
// authorization can extend the static pose. A later pause cannot revive it.
inline bool permit(const Pulse& p,Id subject,bool other,U expires,U now,bool scene=false){
    if(p.scene!=scene||!expires||now<=expires||!p.at||!p.since||p.since>p.at||p.at>now||now-p.at>stale||
       p.since>expires||p.at-p.since<settle||!subject.valid()||!p.player.valid())return false;
    if(scene&&p.partner==p.player)return false;
    if(other)return !(p.player==subject)&&p.partner==subject;
    return p.player==subject;
}
struct alignas(64) Page {
    std::atomic<U> seq{0},at{0},since{0},a{0},b{0},c{0},d{0},mode{0};
    void put(const Pulse& s){
        ++seq;at.store(s.at);since.store(s.since);
        a.store(s.player.a);b.store(s.player.b);c.store(s.partner.a);d.store(s.partner.b);
        mode.store(s.scene?1:0);
        ++seq;
    }
    Pulse get() const {
        const auto start=seq.load();
        if(!start||(start&1))return {};
        const auto m=mode.load();
        if(m>1)return {};
        Pulse result{at.load(),since.load(),{a.load(),b.load()},{c.load(),d.load()},m==1};
        return start==seq.load()?result:Pulse{};
    }
};
static_assert(std::atomic<U>::is_always_lock_free&&sizeof(Page)==64,"64-bit publication required");
inline bool name(wchar_t (&out)[100]){
    FILETIME t{},end{},k{},u{};
    if(!GetProcessTimes(GetCurrentProcess(),&t,&end,&k,&u))return false;
    return swprintf_s(out,L"Local\\ShadesUp.Pause.2.%08lX.%08lX%08lX",GetCurrentProcessId(),t.dwHighDateTime,t.dwLowDateTime)>0;
}
struct Reader {
    std::atomic<const Page*> page{nullptr};
    U retry=0;
    // Called by the main script alone, never from an animation job.
    bool connect(U now){
        if(page.load()||retry>now)return false;
        retry=now+3500;
        wchar_t n[100]{};
        if(!name(n))return false;
        HANDLE h=OpenFileMappingW(FILE_MAP_READ,FALSE,n);
        if(!h)return false;
        const auto p=static_cast<const Page*>(MapViewOfFile(h,FILE_MAP_READ,0,0,sizeof(Page)));
        CloseHandle(h);
        if(!p)return false;
        page.store(p);return true;
    }
    Pulse get() const {
        const auto p=page.load();
        return p?p->get():Pulse{};
    }
    ~Reader(){if(const auto p=page.exchange(nullptr))UnmapViewOfFile(p);}
};
}
