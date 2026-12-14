// Independent VISE 1.1 time source. No input, drawing, rig control, file I/O or audio.
#include "sdk/vise.h"
#include "../src/photo_clock.h"
#include <new>
#include <cstdio>
#include <cstring>

namespace {
using namespace photoClock;
const vise_host_api_v1* host=nullptr;
vise_handle_t token{};
Page* page=nullptr;
HANDLE mapping=nullptr;
Clock tracker{};
U started=0;
Id leader{};
int prior=0;
vise_str_view_t view(const char* s){return {s,strlen(s)};}
void say(const char* s){if(host&&host->log)host->log(host->ctx,VISE_LOG_INFO,view(s));}
bool read(U code,unsigned count,Id& out,Id input={},unsigned args=0){
    vise_native_ctx_v1 c{}; c.size=sizeof c;c.arg_count=args;
    c.args[0]=input.a;c.args[1]=input.b;
    if(host->invoke_native(host->ctx,code,&c)!=VISE_OK||c.return_count<count)return false;
    out={c.returns[0],c.returns[1]};return true;
}
bool blocked(U code){
    Id v{};return !read(code,1,v)||(v.a&255u)!=0;
}
Id persistent(uint32_t hash){
    Id id{},actor{};
    if(!read(0xCFF4391AEED220A9ull,2,id,{hash,0},1)||!id.valid()||
       !read(0x9351E011CE38F58Eull,2,actor,id,2))return {};
    return actor;
}
void updateState(int state,U now,const Pulse& p={}){
    page->put(p);
    if(state!=prior){
        char buf[196]{};
        if(state==1){
            started=now;
            sprintf_s(buf,"Shades Up pause confirmed, player=1 companion=%d",int(p.partner.valid()));
        }else if(state==0){
            sprintf_s(buf,"Shades Up clock resumed, previous state=%d, held=%llums",prior,
                static_cast<unsigned long long>(prior==1&&started?now-started:0));
        }else sprintf_s(buf,"Shades Up pause suppressed reason=%d",state);
        say(buf);
        prior=state;
    }
}
void VISE_CALL sample(void*,double){
    if(!page||!host)return;
    const U now=GetTickCount64();
    Id game{};
    if(!read(0x582C0998B0981713ull,1,game)){
        tracker.clear();leader={};updateState(2,now);return;
    }
    if(!tracker.stopped(now,uint32_t(game.a))){
        leader={};if(prior)updateState(0,now);
        return;
    }
    // Never accept a character change, scene transition or cinematic camera
    // as an uninterrupted still. Reacquisition needs a new, live binding.
    Id player{};
    int skip=0;
    if(!read(0x6471F11FF69D8A77ull,2,player)||!player.valid())skip=3;
    else if(blocked(0xAD6886E212DF34E0ull))skip=4;
    else if(blocked(0x20D007B80AB8D37Full))skip=5;
    else if(blocked(0x5729033625EDA6F2ull))skip=6;
    else if(blocked(0xCE552407408387F8ull))skip=7;
    else if(leader.valid()&&!(leader==player))skip=8;
    if(skip){
        tracker.clear();leader={};updateState(skip,now);return;
    }
    leader=player;
    const Id j=persistent(0x072B3FF4u),l=persistent(0xD058819Fu);
    Id other{};
    if(j==player&&!(l==player))other=l;
    else if(l==player&&!(j==player))other=j;
    updateState(1,now,{now,tracker.first,player,other});
}
void cleanup(){
    if(page){page->put({});UnmapViewOfFile(page);page=nullptr;}
    if(mapping){CloseHandle(mapping);mapping=nullptr;}
    token={};host=nullptr;prior=0;tracker.clear();leader={};started=0;
}
}
VISE_PLUGIN_ENTRY(const vise_host_api_v1* api,vise_plugin_info_v1* info){
    if(!vise_host_compatible(api)||!api->register_tick||!api->unregister_tick||!api->invoke_native)return VISE_ERR_ABI_MISMATCH;
    if(!info)return VISE_ERR_INVALID_ARG;
    if(host)return VISE_ERR_ALREADY_REGISTERED;
    *info={sizeof(*info),VISE_ABI_MAJOR,VISE_ABI_MINOR,view("Shades Up Photo"),view("0.1.0-beta.1"),view("JokerXue and Iris (ChatGPT)")};
    wchar_t n[100]{};
    if(!photoClock::name(n))return VISE_ERR_UNAVAILABLE;
    HANDLE file=CreateFileMappingW(INVALID_HANDLE_VALUE,nullptr,PAGE_READWRITE,0,sizeof(photoClock::Page),n);
    if(!file)return VISE_ERR_UNAVAILABLE;
    if(GetLastError()==ERROR_ALREADY_EXISTS){CloseHandle(file);return VISE_ERR_ALREADY_REGISTERED;}
    void* mem=MapViewOfFile(file,FILE_MAP_WRITE,0,0,sizeof(photoClock::Page));
    if(!mem){CloseHandle(file);return VISE_ERR_OUT_OF_MEMORY;}
    mapping=file;
    page=new(mem) photoClock::Page{};host=api;
    const auto status=host->register_tick(host->ctx,sample,nullptr,&token);
    if(status!=VISE_OK){cleanup();return status;}
    say("Shades Up Photo 0.1.0-beta.1 ready. Pause clock only.");
    return VISE_OK;
}
VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1* api){
    if(!api||api!=host)return;
    if(vise_handle_valid(token))host->unregister_tick(host->ctx,token);
    cleanup();
}
