#include "sdk/vise.h"
#include "../src/photo_clock.h"
#include <cstdio>
#include <atomic>
#include <thread>
#include <cassert>

using namespace photoClock;
namespace {
vise_tick_fn onframe=nullptr;
void* user=nullptr;
uint32_t game=78967;
unsigned deny=0;
bool wrong=false;
bool change=false;
bool cut=false,cinematic=false;
U sceneId=0x123456789abc,nonClock=0;
int seen=0;
const Id j{0x1111,0x1337},l{0x2222,0x2304};
vise_status_t VISE_CALL add(void*,vise_tick_fn fn,void* u,vise_handle_t* t){
    onframe=fn;user=u;*t={42,2};return VISE_OK;
}
vise_status_t VISE_CALL cancel(void*,vise_handle_t t){
    assert(t.id==42);onframe=nullptr;return VISE_OK;
}
void VISE_CALL note(void*,vise_log_level_t,vise_str_view_t s){
    if(seen++<4)printf("%.*s\n",int(s.len),s.data);
}
vise_status_t VISE_CALL native(void*,U code,vise_native_ctx_v1* c){
    assert(c->size==sizeof(*c));
    c->return_count=1;Id id{};
    if(code!=0x582C0998B0981713ull)++nonClock;
    switch(code){
    case 0x582C0998B0981713ull:if(deny==2)return VISE_ERR_UNAVAILABLE;c->returns[0]=game;return VISE_OK;
    case 0x6471F11FF69D8A77ull:
        if(deny==3)return VISE_ERR_UNAVAILABLE;
        id=change?l:j;
        if(deny==8)++id.b;
        if(deny==9)return VISE_OK;
        break;
    case 0xAD6886E212DF34E0ull:c->returns[0]=deny==4;return VISE_OK;
    case 0x20D007B80AB8D37Full:c->returns[0]=deny==5;return VISE_OK;
    case 0x5729033625EDA6F2ull:
        if(deny==6)return VISE_ERR_UNAVAILABLE;
        c->returns[0]=deny==10?2:cut;return VISE_OK;
    case 0xCE552407408387F8ull:
        if(deny==11)return VISE_ERR_UNAVAILABLE;
        c->returns[0]=deny==22?2u:unsigned(cinematic);return VISE_OK;
    case 0x184772FFFD0C6410ull:assert(cut);c->returns[0]=deny==12;return VISE_OK;
    case 0x005D10DBF313339Cull:assert(cut);c->returns[0]=deny==13;return VISE_OK;
    case 0x9537FF710F2109A1ull:
        assert(cut&&c->arg_count==2&&c->args[0]==(change?l:j).a&&c->args[1]==(change?l:j).b);
        if(deny==14)return VISE_ERR_UNAVAILABLE;
        c->returns[0]=deny==15?0:(deny==16?~U{0}:sceneId);return VISE_OK;
    case 0xCFF4391AEED220A9ull:
        assert(c->arg_count==1);
        if(deny==17&&c->args[0]==0xD058819Fu)return VISE_ERR_UNAVAILABLE;
        id={c->args[0],1};break;
    case 0x9351E011CE38F58Eull:assert(c->arg_count==2&&c->args[1]==1);id=c->args[0]==0x072B3FF4u?j:l;
       if(deny==18&&id==j)return VISE_OK;
       if(deny==19&&id==l)++id.b;
       if(deny==20)id=id==j?l:j;
       if(deny==21&&id==l)id={};
       if(wrong)id=j;break;
    default:assert(false);return VISE_ERR_NOT_SUPPORTED;
    }
    c->return_count=2;c->returns[0]=id.a;c->returns[1]=id.b;
    return VISE_OK;
}
void advance(unsigned duration){
    const auto first=GetTickCount64();do{onframe(user,.016);Sleep(9);}while(GetTickCount64()-first<duration);
    onframe(user,.016);
}
}
int main(){
    for(U hz:{24,30,60,120,165}){
        Clock timeline;const U t0=5000;
        const U end=t0+13280;
        const U expires=t0+202;
        for(U f=0;t0+1000*f/hz<end;++f){
            const U now=t0+1000*f/hz;
            bool paused=timeline.stopped(now,game);
            if(now<=expires)continue;
            assert(paused);
            const Pulse p{now,timeline.first,j,l};
            assert(permit(p,j,false,expires,now));
            assert(permit(p,l,true,expires,now));
            assert(!permit(p,l,false,expires,now)&&!permit(p,j,true,expires,now));
            assert(!permit(p,j,false,expires,now+stale+1));
            assert(!permit(p,j,false,t0-1,now));
            assert(!permit(p,{j.a,j.b+1},false,expires,now));
            const Pulse s{now,timeline.first,j,l,true};
            assert(permit(s,j,false,expires,now,true)&&permit(s,l,true,expires,now,true));
            assert(!permit(s,j,false,expires,now)&&!permit(p,l,true,expires,now,true));
            assert(!permit(s,{l.a,l.b+1},true,expires,now,true));
            assert(!permit(s,l,true,expires,now+stale+1,true));
            assert(!permit(s,j,false,t0-1,now,true));
            assert(!permit({now,timeline.first,j,j,true},j,false,expires,now,true));
        }
        assert(!timeline.stopped(end,game+1));
        assert(!timeline.stopped(end+500,game+1));
        assert(!timeline.stopped(end+510,game+1));
    }
    puts("PASS continuous 13.28 s simulated pauses at 24/30/60/120/165 Hz, changed owner, stale clock and resume.");
    Page shared{};std::atomic<bool> running{true};
    std::thread writer([&](){
        for(U i=1;i<=120000;i++)shared.put(Pulse{i,i,{i,i},{i,i},bool(i&1)});
        running=false;
    });
    do{const auto p=shared.get();assert(p.at==p.since&&p.at==p.partner.a&&p.at==p.player.b&&p.player==p.partner&&p.scene==bool(p.at&1));}while(running.load());
    writer.join();puts("PASS 120000 concurrent signal updates; no mixed actors or modes.");
    shared.mode.store(2);assert(!shared.get().at);
    wchar_t n[100]{};assert(name(n)&&wcsstr(n,L"ShadesUp.Pause.2."));
    Reader reader;assert(!reader.connect(1));
    auto mod=LoadLibraryW(L".\\ShadesUpPhoto.asi");assert(mod);
    auto start=reinterpret_cast<vise_plugin_entry_fn>(GetProcAddress(mod,"vise_plugin_init"));
    auto stop=reinterpret_cast<vise_plugin_shutdown_fn>(GetProcAddress(mod,"vise_plugin_shutdown"));
    assert(start&&stop);
    vise_host_api_v1 h{};
    vise_plugin_info_v1 info{};
    assert(start(&h,&info)==VISE_ERR_ABI_MISMATCH);
    h.size=sizeof h;h.abi_major=1;h.abi_minor=1;h.log=note;h.register_tick=add;h.unregister_tick=cancel;h.invoke_native=native;
    assert(start(&h,&info)==VISE_OK&&onframe&&reader.connect(GetTickCount64()));
    assert(start(&h,&info)==VISE_ERR_ALREADY_REGISTERED);
    for(int i=0;i<6;i++){++game;advance(17);assert(!reader.get().at);}
    assert(nonClock==0);
    const U expiry=GetTickCount64()+interval;
    advance(550);
    assert(permit(reader.get(),j,false,expiry,GetTickCount64())&&permit(reader.get(),l,true,expiry,GetTickCount64()));
    Sleep(250);assert(!permit(reader.get(),j,false,expiry,GetTickCount64()));
    advance(124);assert(!permit(reader.get(),j,false,expiry,GetTickCount64()));
    ++game;advance(10);assert(!reader.get().at);
    for(unsigned failure:{2u,3u,4u,5u,6u,8u,9u,10u,11u,18u,22u}){
        deny=failure;++game;advance(110);assert(!reader.get().at);
    }
    deny=0;cinematic=true;++game;
    const U movieExpiry=GetTickCount64()+interval;
    advance(460);
    auto movie=reader.get();
    assert(!movie.scene&&permit(movie,j,false,movieExpiry,GetTickCount64()));
    assert(permit(movie,l,true,movieExpiry,GetTickCount64()));
    assert(!permit(movie,l,true,movieExpiry,GetTickCount64(),true));
    for(unsigned missing:{17u,21u,19u}){
        deny=missing;onframe(user,.016);auto single=reader.get();
        assert(single.player==j&&!single.partner.valid()&&single.since==movie.since);
        assert(permit(single,j,false,movieExpiry,GetTickCount64()));
        assert(!permit(single,l,true,movieExpiry,GetTickCount64()));
        deny=0;onframe(user,.016);assert(reader.get().partner==l);
    }
    cinematic=false;onframe(user,.016);assert(reader.get().since==movie.since);
    deny=20;onframe(user,.016);assert(!reader.get().at);
    deny=17;++game;advance(120);
    assert(reader.get().player==j&&!reader.get().partner.valid());
    deny=0;onframe(user,.016);assert(!reader.get().partner.valid());
    ++game;advance(120);assert(reader.get().player==j&&reader.get().partner==l);
    change=true;advance(20);assert(!reader.get().at);
    advance(120);assert(reader.get().player==l&&reader.get().partner==j);
    deny=18;onframe(user,.016);
    assert(reader.get().player==l&&!reader.get().partner.valid());
    deny=17;onframe(user,.016);assert(!reader.get().at);
    deny=0;wrong=true;change=false;++game;advance(120);assert(!reader.get().at);
    wrong=false;++game;advance(120);assert(reader.get().player==j);
    puts("PASS cinematic freeze, both directions, missing companion, changed identity, duplicate and missing player.");
    cut=true;cinematic=true;
    onframe(user,.016);assert(!reader.get().at); // photo -> scene
    const U before=nonClock;
    for(int i=0;i<20;++i){++game;onframe(user,.016);assert(!reader.get().at);}
    assert(nonClock==before);
    const U sceneExpiry=GetTickCount64()+interval;
    advance(125);assert(reader.get().scene); // first entry has no cooldown
    advance(335);
    const auto p=reader.get();
    assert(p.scene&&permit(p,j,false,sceneExpiry,GetTickCount64(),true));
    assert(permit(p,l,true,sceneExpiry,GetTickCount64(),true)&&!permit(p,j,false,sceneExpiry,GetTickCount64()));
    for(unsigned missing:{17u,21u}){
        deny=missing;onframe(user,.016);const auto only=reader.get();
        assert(only.scene&&only.player==j&&!only.partner.valid()&&only.since==p.since);
        assert(permit(only,j,false,sceneExpiry,GetTickCount64(),true));
        assert(!permit(only,l,true,sceneExpiry,GetTickCount64(),true));
        deny=0;onframe(user,.016);assert(reader.get().partner==l);
    }
    // Give both actors a fresh lease immediately before losing the scene.
    // A new pause on the same handles must not extend either old lease.
    for(unsigned reason:{0u,1u,19u,20u,5u,4u,6u,2u}){
        const U oldExpiry=GetTickCount64()+interval;
        if(reason==0)sceneId+=U{1}<<32; // identical actors, different scene
        else if(reason==1)++game;     // one moving frame, same scene
        else deny=reason;
        onframe(user,.016);assert(!reader.get().at);
        deny=0;advance(125);
        assert(GetTickCount64()<oldExpiry&&!reader.get().at);
        const U newExpiry=GetTickCount64()+interval;
        advance(395);
        const auto resumed=reader.get();
        const U now=GetTickCount64();
        assert(resumed.scene&&resumed.since>oldExpiry&&resumed.at-resumed.since>=settle);
        assert(!permit(resumed,j,false,oldExpiry,now,true)&&!permit(resumed,l,true,oldExpiry,now,true));
        assert(permit(resumed,j,false,newExpiry,now,true)&&permit(resumed,l,true,newExpiry,now,true));
    }
    const U preGap=GetTickCount64()+interval;
    Sleep(245);assert(!permit(reader.get(),j,false,GetTickCount64()-1,GetTickCount64(),true));
    onframe(user,.016);assert(!reader.get().at);
    advance(125);assert(!reader.get().at);
    advance(350);assert(reader.get().scene&&reader.get().since>preGap);
    assert(!permit(reader.get(),j,false,preGap,GetTickCount64(),true));
    puts("PASS sub-350ms scene changes, same-actor interruptions, stale callbacks and reacquisition with new leases only.");
    for(unsigned failure:{2u,3u,4u,5u,6u,8u,9u,10u,11u,12u,13u,14u,15u,16u,18u,22u}){
        deny=failure;++game;advance(110);assert(!reader.get().at);
    }
    wrong=true;deny=0;++game;advance(105);assert(!reader.get().at);
    wrong=false;deny=21;cinematic=false;++game;advance(125);
    assert(reader.get().scene&&reader.get().player==j&&!reader.get().partner.valid());
    deny=0;change=true;onframe(user,.016);assert(!reader.get().at);
    advance(130);assert(!reader.get().at);
    advance(350);assert(reader.get().scene&&reader.get().player==l&&reader.get().partner==j);
    deny=18;onframe(user,.016);assert(reader.get().scene&&reader.get().player==l&&!reader.get().partner.valid());
    deny=0;onframe(user,.016);assert(reader.get().partner==j);
    cut=false;onframe(user,.016);assert(!reader.get().at);
    advance(130);assert(!reader.get().scene&&reader.get().player==l); // photo ignores the scene-only barrier
    puts("PASS cutscene identities, camera, fades, mode/scene transitions, native errors, stale and moving clock.");
    stop(&h);assert(!onframe&&!reader.get().at);
    FreeLibrary(mod);
    puts("PASS real ASI load, ABI validation, shared clock, paused/released, identity, scene guards, unavailable calls and shutdown under mock host.");
}
