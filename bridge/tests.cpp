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
    switch(code){
    case 0x582C0998B0981713ull:if(deny==2)return VISE_ERR_UNAVAILABLE;c->returns[0]=game;return VISE_OK;
    case 0x6471F11FF69D8A77ull:if(deny==3)return VISE_ERR_UNAVAILABLE;id=change?l:j;break;
    case 0xAD6886E212DF34E0ull:c->returns[0]=deny==4;return VISE_OK;
    case 0x20D007B80AB8D37Full:c->returns[0]=deny==5;return VISE_OK;
    case 0x5729033625EDA6F2ull:c->returns[0]=deny==6;return VISE_OK;
    case 0xCE552407408387F8ull:c->returns[0]=deny==7;return VISE_OK;
    case 0xCFF4391AEED220A9ull:assert(c->arg_count==1);id={c->args[0],1};break;
    case 0x9351E011CE38F58Eull:assert(c->arg_count==2&&c->args[1]==1);id=c->args[0]==0x072B3FF4u?j:l;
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
        }
        assert(!timeline.stopped(end,game+1));
        assert(!timeline.stopped(end+500,game+1));
        assert(!timeline.stopped(end+510,game+1));
    }
    puts("PASS continuous 13.28 s simulated pauses at 24/30/60/120/165 Hz, changed owner, stale clock and resume.");
    Page shared{};std::atomic<bool> running{true};
    std::thread writer([&](){
        for(U i=1;i<=120000;i++)shared.put(Pulse{i,i,{i,i},{i,i}});
        running=false;
    });
    do{const auto p=shared.get();assert(p.at==p.since&&p.at==p.partner.a&&p.at==p.player.b&&p.player==p.partner);}while(running.load());
    writer.join();puts("PASS 120000 concurrent signal updates; no mixed actor records.");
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
    const U expiry=GetTickCount64()+interval;
    advance(550);
    assert(permit(reader.get(),j,false,expiry,GetTickCount64())&&permit(reader.get(),l,true,expiry,GetTickCount64()));
    Sleep(250);assert(!permit(reader.get(),j,false,expiry,GetTickCount64()));
    advance(124);assert(!permit(reader.get(),j,false,expiry,GetTickCount64()));
    ++game;advance(10);assert(!reader.get().at);
    for(deny=2;deny<=7;deny++){
        ++game;advance(110);assert(!reader.get().at);
    }
    deny=0;++game;advance(120);assert(reader.get().player==j);
    change=true;advance(20);assert(!reader.get().at);
    advance(120);assert(reader.get().player==l&&reader.get().partner==j);
    wrong=true;change=false;++game;advance(120);assert(!reader.get().partner.valid());
    stop(&h);assert(!onframe&&!reader.get().at);
    FreeLibrary(mod);
    puts("PASS real ASI load, ABI validation, shared clock, paused/released, identity, scene guards, unavailable calls and shutdown under mock host.");
}
