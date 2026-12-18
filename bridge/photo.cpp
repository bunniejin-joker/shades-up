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
U sceneFloor=0;
struct PauseSource {
    Id player{},partner{};
    U sceneId=0;
    bool jason=false;
} active;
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
bool persistent(uint32_t hash,Id& actor){
    Id id{};
    return read(0xCFF4391AEED220A9ull,2,id,{hash,0},1)&&id.valid()&&
           read(0x9351E011CE38F58Eull,2,actor,id,2);
}
void updateState(int state,U now,const Pulse& p={}){
    page->put(p);
    if(state!=prior){
        char buf[196]{};
        if(state==1){
            started=now;
            sprintf_s(buf,"Shades Up pause confirmed, player=1 companion=%d scene=%d",int(p.partner.valid()),int(p.scene));
        }else if(state==0){
            sprintf_s(buf,"Shades Up clock resumed, previous state=%d, held=%llums",prior,
                static_cast<unsigned long long>(prior==1&&started?now-started:0));
        }else sprintf_s(buf,"Shades Up pause suppressed reason=%d",state);
        say(buf);
        prior=state;
    }
}
void releaseSource(U now){
    // An old static binding can still be live when the same actor changes
    // scene. The next pause must start strictly after its latest expiry.
    // Arm once on loss of an observed scene, not on every moving frame.
    if(active.sceneId)sceneFloor=now+interval+1;
    active={};
}
void reject(int reason,U now){
    tracker.clear();releaseSource(now);updateState(reason,now);
}
void VISE_CALL sample(void*,double){
    if(!page||!host)return;
    const U now=GetTickCount64();
    Id game{};
    if(!read(0x582C0998B0981713ull,1,game)){
        reject(2,now);return;
    }
    if(!tracker.stopped(now,uint32_t(game.a))){
        releaseSource(now);if(prior)updateState(0,now);
        return;
    }
    // No identity or scene calls while the clock is advancing. A cinematic
    // camera alone is never a cutscene. Native failures are not positive IDs.
    Id player{},cut{},camera{};
    int skip=0;
    if(!read(0x6471F11FF69D8A77ull,2,player)||!player.valid())skip=3;
    else if(blocked(0xAD6886E212DF34E0ull))skip=4;
    else if(blocked(0x20D007B80AB8D37Full))skip=5;
    else if(!read(0x5729033625EDA6F2ull,1,cut)||(cut.a&255u)>1)skip=6;
    // Both scripted and gameplay cameras can freeze without a story cut.
    // Reject failed or malformed camera queries, not a valid cinematic flag.
    else if(!read(0xCE552407408387F8ull,1,camera)||(camera.a&255u)>1)skip=7;
    else if(active.player.valid()&&!(active.player==player))skip=8;
    if(skip){reject(skip,now);return;}
    const bool scene=(cut.a&255u)!=0;
    if(active.player.valid()&&scene!=(active.sceneId!=0)){reject(9,now);return;}
    Id j{},l{},other{},sceneId{};
    const bool knownJ=persistent(0x072B3FF4u,j),knownL=persistent(0xD058819Fu,l);
    const bool isJ=knownJ&&j==player,isL=knownL&&l==player;
    // A full player handle must match exactly one persistent lead. Failure
    // to resolve the other role only disables that role's pause extension.
    if(isJ==isL){reject(10,now);return;}
    if(isJ?knownL:knownJ)other=isJ?l:j;
    if(active.player.valid()&&active.jason!=isJ){reject(12,now);return;}
    if(scene){
        if(blocked(0x184772FFFD0C6410ull)||blocked(0x005D10DBF313339Cull)){reject(5,now);return;}
        // ANIMSCENE::_FIND_SCENE_FOR_ENTITY takes one 128-bit entity handle.
        // Treat the result solely as a continuity token, never as an actor.
        if(!read(0x9537FF710F2109A1ull,1,sceneId,player,2)||!sceneId.a||sceneId.a==~U{0}){
            reject(11,now);return;
        }
        if(active.player.valid()&&active.sceneId!=sceneId.a){reject(12,now);return;}
    }
    // Keep the original identity across a temporary missing companion.
    // An incoming replacement cannot inherit that actor's existing lease.
    if(!active.player.valid())active={player,other,sceneId.a,isJ};
    else if(other.valid()&&!(active.partner==other)){
        if(scene&&active.partner.valid()){reject(12,now);return;}
        other={};
    }
    const U since=scene&&tracker.first<sceneFloor?sceneFloor:tracker.first;
    if(now<since||now-since<settle){
        if(prior!=13)updateState(13,now);
        return;
    }
    updateState(1,now,{now,since,player,other,scene});
}
void cleanup(){
    if(page){page->put({});UnmapViewOfFile(page);page=nullptr;}
    if(mapping){CloseHandle(mapping);mapping=nullptr;}
    token={};host=nullptr;prior=0;tracker.clear();active={};started=sceneFloor=0;
}
}
VISE_PLUGIN_ENTRY(const vise_host_api_v1* api,vise_plugin_info_v1* info){
    if(!vise_host_compatible(api)||!api->register_tick||!api->unregister_tick||!api->invoke_native)return VISE_ERR_ABI_MISMATCH;
    if(!info)return VISE_ERR_INVALID_ARG;
    if(host)return VISE_ERR_ALREADY_REGISTERED;
    *info={sizeof(*info),VISE_ABI_MAJOR,VISE_ABI_MINOR,view("Shades Up Photo"),view("0.1.0-beta.3"),view("JokerXue and Iris (ChatGPT)")};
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
    say("Shades Up Photo 0.1.0-beta.3 ready. Photo, cinematic and cutscene pause clock.");
    return VISE_OK;
}
VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1* api){
    if(!api||api!=host)return;
    if(vise_handle_valid(token))host->unregister_tick(host->ctx,token);
    cleanup();
}
