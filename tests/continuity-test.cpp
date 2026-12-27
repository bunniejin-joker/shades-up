#define NOMINMAX
#include <windows.h>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include "lens64.h"
#include "reach67.h"
#include "lens_slots.h"
#include "photo_clock.h"
#include "mount29.h"
using namespace shadePose;
using Ped=photoClock::Id;
static uint64_t ticks=100;
static unsigned long assertions;
#define checkTest(x) do{++assertions;if(!(x)){printf("FAILED at %d: %s\n",__LINE__,#x);exit(2);}}while(0)
static unsigned updates=0,hands=0;
void mockUpdate(uintptr_t){++updates;}
using UpdateFn=void(*)(uintptr_t);
const uintptr_t g_base=reinterpret_cast<uintptr_t>(&mockUpdate),kSkelUpdate=0;
std::atomic<unsigned long> armBlocked67{0};
std::atomic<int> g_poseFault{0};
struct Arm67{int test=1;};
bool hand67(const Arm67&,uintptr_t,uintptr_t,int,const Point&,reach67::Beat){++hands;return true;}
mount29::Worn nextProof;
namespace metaped {
mount29::Worn selected29(const Ped&,uint64_t ped,uint32_t item,uintptr_t def){
   return mount29::capture(ped,nextProof.meta,nextProof.poolCell,item,def);
}
}
#define GetTickCount64() ticks
#include "actual-poses.inc"
#undef GetTickCount64
template<class T> void setv(uint8_t* p,size_t off,T v){memcpy(p+off,&v,sizeof(v));}
struct Example{
 int i=0;
 alignas(16) uint8_t obj[512]{},ped[256]{},pool[72]{},meta[512]{},block[128]{},def[128]{},layout[196]{};
 alignas(16) uint8_t buf[70000]{};
 uintptr_t poolPtr=0;
 uint32_t flags=0x100000u;
 int16_t parents[640]{};
 uint32_t item=0;
 Rig64 rig;
 Pair63 pair;
 Ped actor{};
 Skel sk;
 void reset(int lead,bool up,int hair=1){
    i=lead;item=i?0x11223344u:0x55667788u;
    int head=i?218:220,root=i?290:302,base=i?560:596;
    poolPtr=uintptr_t(pool);
    setv(pool,0,uintptr_t(ped));setv(pool,8,uint32_t(256));setv(pool,0x28,uintptr_t(&flags));
    setv(ped,0x9C,uint32_t(80+i));setv(meta,0x160,uint32_t(2));setv(meta,0x168,uintptr_t(block));
    setv(block,0x28,uintptr_t(def));setv(def,0x50,item);setv(def,0x54,0xD49A5421u);
    parents[root]=root-1;parents[root-1]=head;
    setv(layout,0x40,uintptr_t(parents));setv(obj,0,uintptr_t(buf));setv(obj,0x18,uintptr_t(layout));
    setv(obj,0x1d8,base);setv(obj,0x1d4,base);setv(obj,0x1d0,base);
    sk={uintptr_t(obj),uintptr_t(buf),base,(uint32_t)base,(uint32_t)base};
    setv(buf,sk.slotTab()-uintptr_t(buf)+root*2,(int16_t)root);
    rig={root,root,root-1,base,base,head,false,true};
    rig.selectedLead=i;rig.selectedItem=item;rig.selectedDef=uintptr_t(def);rig.photoReady=true;
    pair=baseFor(mountFor(i,hair));
    pair.high=anchor(mountFor(i,hair),defaults(mountFor(i,hair)));
    pair=aim64(pair,up);actor={0x120ull+lead,0x444ull+lead};
    ground();
 }
 void ground(){
    auto d=buf+48*rig.slot;
    memcpy(d,pair.low.q,16);memcpy(d+16,pair.low.p,12);
 }
 bool atDest(){
    auto d=buf+48*rig.slot;
    return memcmp(d,pair.high.q,16)==0&&memcmp(d+16,pair.high.p,12)==0;
 }
 void bind(int channel,bool publish){
    Fixed29 fixed;
    nextProof.meta=uintptr_t(meta);nextProof.poolCell=uintptr_t(&poolPtr);
    checkTest(prep29(fixed,actor,uintptr_t(ped),sk,channel,pair,rig,ticks));
    AcquireSRWLockExclusive(&lensGuard);
    keep29(fixed,ticks);
    if(publish){
        ++lensEpoch[channel];lensPass[channel]=fixed.pass;lensOn.fetch_or(1u<<channel);
    }
    ReleaseSRWLockExclusive(&lensGuard);
 }
 void pose(bool after=false){lensPose(uintptr_t(obj),after);}
} l,j;


#include <string>
namespace metaped {
uintptr_t pedObject(Ped p){return (p==l.actor)?uintptr_t(l.ped):(p==j.actor?uintptr_t(j.ped):0);}
}
namespace bodyshape{
static bool check(){return true;}
std::atomic<bool> g_coreFault{false};
static std::string g_poseWhy;
static bool openSkel(uintptr_t p,Skel& out){
    if(p==uintptr_t(l.ped)){out=l.sk;return true;}
    if(p==uintptr_t(j.ped)){out=j.sk;return true;}
    return false;
}
int boneIndex(uintptr_t object,const char* bone){
    if(strcmp(bone,"skel_head"))return -1;
    if(object==l.sk.obj)return l.rig.head;
    if(object==j.sk.obj)return j.rig.head;
    return -1;
}
#include "actual-read.inc"
}
namespace shadePose{
#include "known.inc"
}
void testKnown(){
    Rig64 r{};
    for(int i:{0,1})for(bool up:{false,true})for(int h:{1,2}){
        auto& subject=i?j:l;
        subject.reset(i,up,h);
        checkTest(known29(subject.actor,i,subject.pair,r));
        checkTest(r.root==subject.rig.root&&r.slot==subject.rig.slot&&r.parent==subject.rig.parent);
        checkTest(!known29(subject.actor,1-i,subject.pair,r));
        auto root=subject.rig.root;
        subject.parents[root]=root-3;
        checkTest(!known29(subject.actor,i,subject.pair,r));
        subject.parents[root]=root-1;
        subject.parents[root-1]=root;
        checkTest(!known29(subject.actor,i,subject.pair,r));
        subject.parents[root-1]=subject.rig.head;
        setv(subject.buf,48*root+16,0.95f);
        checkTest(!known29(subject.actor,i,subject.pair,r));
        subject.ground();g_poseFault.store(1);
        checkTest(!known29(subject.actor,i,subject.pair,r));g_poseFault.store(0);
    }
    printf("PASS exact local mount when world points are unloaded, rejecting broken hierarchy and wrong leads.\n");
}

void lose(){releaseLens(0);releaseLens(1);}

// Use the very same animation callbacks and synthetic slot tables on both builds.
alignas(16) static uint8_t otherbuf[70000], baseline[70000];
void ground31(Example& x,uint8_t* base){
    auto d=base+48*x.rig.slot;
    memcpy(d,x.pair.low.q,16); memcpy(d+16,x.pair.low.p,12);
    if(x.i && shadePose::isDisplay(x.pair.high)){
        const float nose[3]={.000507f,.002731f,.000750f};
        memcpy(d+16,nose,sizeof(nose));
    }
}
bool right31(Example& x,uint8_t* base){
    auto d=base+48*x.rig.slot;
    return !memcmp(d,x.pair.high.q,16)&&!memcmp(d+16,x.pair.high.p,12);
}
void prepare31(Example& x,int i,bool up,int hair){
    x.reset(i,up,hair);
    const auto table=x.sk.slotTab()-uintptr_t(x.buf);
    setv(x.buf,table+2*x.rig.head,(int16_t)x.rig.head);
    setv(x.buf,table+2*x.rig.parent,(int16_t)x.rig.parent);
    if(i&&hair==2&&up)x.pair.high=anchor(2,Offset{2,-1,1});
    memcpy(otherbuf,x.buf,sizeof(otherbuf));
    x.bind(0,true);
}
static int run31(int i,int hair,bool up,int period,bool late,int frames,bool detached){
    Example& x=i?j:l;
    cancel29(0);cancel29(1);requests29.store(0);
    prepare31(x,i,up,hair);
    if(detached)releaseLens(0);
    int failed=0,both=0;
    auto denied=rejected29.load();
    for(int k=0;k<frames;k++){
        ticks+=33;
        if(!detached&&(requests29.exchange(0)||k%4==0)){
           x.sk.buf=*reinterpret_cast<uintptr_t*>(x.obj);
           x.bind(0,true);
        }
        uint8_t* a=((k/period)%2)?otherbuf:x.buf;
        uint8_t* b=a==x.buf?otherbuf:x.buf;
        setv(x.obj,0,uintptr_t(a));
        ground31(x,a);memcpy(baseline,b,sizeof(baseline));
        x.pose();
        bool missed=!right31(x,a);
        checkTest(!memcmp(baseline,b,sizeof(baseline)));
        if(late){
            setv(x.obj,0,uintptr_t(b));ground31(x,b);
            memcpy(baseline,a,sizeof(baseline));
            x.pose(true);
            checkTest(!memcmp(baseline,a,sizeof(baseline)));
            if(!right31(x,b))failed++;
        }else{
            // Sometimes the game restores the stock mount before the second pass.
            if(k%11==3)ground31(x,a);
            x.pose(true);
            checkTest(!memcmp(baseline,b,sizeof(baseline)));
            if(!right31(x,a)){failed++;if(missed)both++;}
        }
    }
    printf("lead=%d grid=%d up=%d period=%d post-swap=%d detached=%d missed=%d/%d double_miss=%d denied=%lu\n",i,hair,up,period,late,detached,failed,frames,both,rejected29.load()-denied);
    cancel29(i);
    return failed;
}

void protect31(){
    Example& x=j;
    auto& y=l;
    cancel29(0);cancel29(1);
    prepare31(x,1,true,2);
    y.reset(0,true,2);y.bind(1,true);
    auto checkDenied=[&](uint8_t* where){
        setv(x.obj,0,uintptr_t(where));
        unsigned n=updates;
        memcpy(baseline,where,sizeof(baseline));
        x.pose();x.pose(true);
        checkTest(!memcmp(baseline,where,sizeof(baseline)));checkTest(updates==n);
    };
    ground31(x,otherbuf);
    // If the peer's buffer has the same valid layout, it must still be rejected.
    memcpy(y.buf,otherbuf,sizeof(otherbuf));checkDenied(y.buf);
    setv(y.obj,0,uintptr_t(otherbuf));checkDenied(otherbuf);
    setv(y.obj,0,uintptr_t(y.buf));
    size_t p=x.sk.slotTab()-uintptr_t(x.buf);
    auto resetSlot=[&](int bone,int id){ setv(otherbuf,p+2*bone,int16_t(id)); };
    resetSlot(x.rig.root,x.rig.root+1);checkDenied(otherbuf);resetSlot(x.rig.root,x.rig.root);
    resetSlot(x.rig.head,x.rig.slot);checkDenied(otherbuf);resetSlot(x.rig.head,x.rig.head);
    resetSlot(x.rig.parent,x.rig.slot);checkDenied(otherbuf);resetSlot(x.rig.parent,x.rig.parent);
    x.parents[x.rig.parent]=x.rig.parent;checkDenied(otherbuf);x.parents[x.rig.parent]=x.rig.head;
    setv(x.def,0x50,x.item+1);checkDenied(otherbuf);setv(x.def,0x50,x.item);
    setv(x.meta,0x160,0u);checkDenied(otherbuf);setv(x.meta,0x160,2u);
    x.flags^=0x20000;checkDenied(otherbuf);x.flags^=0x20000;
    setv(x.obj,0x1d8,x.sk.n-1);checkDenied(otherbuf);setv(x.obj,0x1d8,x.sk.n);
    setv(x.obj,0x18,uintptr_t(y.layout));checkDenied(otherbuf);setv(x.obj,0x18,uintptr_t(x.layout));
    setv(x.obj,0,uintptr_t(0));x.pose();x.pose(true);checkTest(g_poseFault.load()==0);
    setv(x.obj,0,uintptr_t(0x1000));x.pose();x.pose(true);checkTest(g_poseFault.load()==0);
    auto v=(uint8_t*)VirtualAlloc(nullptr,73728,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
    checkTest(v!=nullptr);memcpy(v,otherbuf,sizeof(otherbuf));
    DWORD prev=0,savep=0;
    checkTest(VirtualProtect(v+3*4096,4096,PAGE_READONLY,&prev));checkDenied(v);
    checkTest(VirtualProtect(v+3*4096,4096,prev,&savep));
    checkTest(VirtualProtect(v+8*4096,4096,PAGE_NOACCESS,&prev));unsigned before=updates;
    x.pose();x.pose(true);checkTest(before==updates);
    checkTest(VirtualProtect(v+8*4096,4096,prev,&savep));
    x.pose(true);checkTest(right31(x,v));checkTest(before+1==updates);
    setv(x.obj,0,uintptr_t(otherbuf));checkTest(VirtualFree(v,0,MEM_RELEASE));
    // Cancel a raised position. Rebinding nose on the next manual selection
    // should stay down through the application of both callbacks.
    cancel29(1);checkDenied(otherbuf);prepare31(x,1,false,2);
    setv(x.obj,0,uintptr_t(otherbuf));ground31(x,otherbuf);
    x.pose(true);checkTest(right31(x,otherbuf));
    checkDenied(otherbuf);cancel29(1);
    prepare31(x,1,true,2);setv(x.obj,0,uintptr_t(otherbuf));ground31(x,otherbuf);ticks+=30001;
    checkDenied(otherbuf);
    cancel29(0);cancel29(1);
    checkTest(!lensOn.load()&&hands==0);
    printf("PASS identity, switched buffers, topology, stale owners, foreign and invalid pages, paired release and manual lowering. checks=%lu\n",assertions);
}
int main(){
   testKnown();
   protect31();
   int first=run31(1,2,true,26,false,900,false);
   int misses=first;
   for(int i:{0,1})for(int h:{1,2})for(bool up:{false,true})for(bool late:{false,true})for(bool detached:{false,true})
      misses+=run31(i,h,up,1,late,365,detached);
   checkTest(hands==0);
   printf("TOTAL missed=%d/12580 checks=%lu, hands=%u\n",misses,assertions,hands);
   checkTest(misses==0);
}
