// Portable offline integration test. SDK data, time and pose delivery are mocked.
// Production read(), tick(), classifier, verification and cache paths run unchanged. All storage is RAM.
#define _CRT_SECURE_NO_WARNINGS
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstdarg>
#include <map>
#include <vector>
#include <string>
#include "source/src/lens64.h"
#include "source/src/hair65.h"
#include <functional>
#include <algorithm>

using Ped=int;
constexpr int FALSE=0;
namespace metaped { struct PieceKey {uint64_t lo=0;uint32_t hi=0;int gender=-1;}; }
namespace mock {
enum class Pos {absent,nose,moving,high};
struct World {
    double time=10;
    Ped actor=12;
    uint64_t model=0xFBF1DAE41545B75Dull;
    uint32_t rawCat79=0xD49A5421u;
    uint32_t scalp=0x1037C777,glass=0x30860462,outfit=0,aux=0;
    int lead=1,total=860;
    bool native718=false,shooting718=false,melee718=false;
    bool ragdoll710=false,swim710=false,dive710=false;
    bool frozen=false,stillStep=false,cut=false,cinema=false,faded=false;
    bool vehicle=false,phone=false,playing=true,hat=false,visible=true,frame=true,hands=true,configOK=true;
    bool deliver=true,enable=true,sdk=true,ambiguous=false,interfere=false;
    float left=460,right=410;
    unsigned long visits=0,writes=0;
    int saves=0;
    Pos pos=Pos::nose;
    int look=-1;bool twoHair=false;
    bool follow=false,story=false,hold=false,badId=false;
    shadePose::Point delivered{};
    bool hasDelivered=false;
    shadePose::Pair63 pair=shadePose::reference64();
    World(){ pair.low.p[0]+=.00012f; pair.high.p[0]+=.0071f;pair.high.p[1]-=.0021f; }
} w;
World other;
bool dual=false,switching=false,otherOn=false;
unsigned long otherCalls=0,otherWrites=0;
World& actorWorld(Ped p){return dual&&p!=w.actor&&p==other.actor?other:w;}
int scenario=0;
double rate=0;
void check(bool ok,const char* expr,int line){
    if(!ok){
        std::printf("FAIL case=%d rate=%.1f time=%.3f line=%d check=%s\n",scenario,rate,w.time,line,expr);
        std::exit(2);
    }
}
}
#define CHECK(x) mock::check(bool(x),#x,__LINE__)
namespace util {
double now(){return mock::w.time;}
std::wstring dataDir(){return L"mock/";}
using Data=std::vector<std::pair<std::string,std::string>>;
std::map<std::wstring,Data> disk;
bool fileExists(const std::wstring& p){return disk.count(p)!=0;}
struct Ini {
    Data kv;
    std::string get(const std::string& k)const{
        for(const auto& row:kv)if(row.first==k)return row.second;
        return {};
    }
    int geti(const std::string& k,int d)const{auto s=get(k);return s.empty()?d:std::atoi(s.c_str());}
    void set(const std::string& k,const std::string& v){
        for(auto& row:kv)if(row.first==k){row.second=v;return;}
        kv.emplace_back(k,v);
    }
    void seti(const std::string& k,int v){set(k,std::to_string(v));}
    bool load(const std::wstring& p){kv.clear();if(!fileExists(p))return false;kv=disk[p];return true;}
    bool save(const std::wstring& p,const char*){
        CHECK(p==L"mock/shades_up_fit.ini");
        if(!mock::w.configOK)return false;
        disk[p]=kv;++mock::w.saves;return true;
    }
    void saveSoon(const std::wstring& p,const char*){
        CHECK(p==L"mock/shades_up_state.ini");
        disk[p]=kv;
    }
};
void log(const char*,...){}
std::string fmt(const char* f,...){
    char b[256];va_list a;va_start(a,f);std::vsnprintf(b,sizeof b,f,a);va_end(a);return b;
}
void notify(const char*,...){}
}
namespace game {bool nativeOk(uint64_t){return mock::w.sdk;}int player(){return 1;}}
namespace PLAYER {bool IS_PLAYER_PLAYING(int){return mock::w.playing;}}
namespace PED {bool IS_PED_USING_ANY_SCENARIO(Ped,int){return false;}}
namespace TASK {
bool IS_PED_RUNNING_TASK_ITEM_INTERACTION(Ped,int){return false;}
int GET_ITEM_INTERACTION_STATE(Ped){return 0;}
int GET_ITEM_INTERACTION_ITEM_ID(Ped,int){return 0;}
}
namespace STREAMING {bool HAS_ANIM_DICT_LOADED(int){return true;}}
namespace ENTITY {bool IS_ENTITY_PLAYING_ANIM(int,int,int,int){return mock::w.native718;}}
namespace shadePose {
using mock::w;using mock::Pos;
bool observe(Frame& f){
    if(!w.frame)return false;
    f={};f.head=w.lead?218:220;f.base=w.lead?560:596;f.total=w.total;
    if(w.pos==Pos::moving)return true;
    const bool up=w.pos==Pos::high;
    f.mounted=true;f.mount=up?w.pair.high:w.pair.low;
    if(w.follow&&w.hasDelivered)f.mount=w.delivered;
    const int root=w.lead?290:302;
    f.points.push_back({root,root-1,root,{up?.174f:.0549f,up?.060f:.1043f,.001f}});
    if(w.lead)f.points.push_back({291,290,291});
    else for(int i:{-1,1})
        f.points.push_back({810+i,root,810+i,{.116f,.035f,.065f*i}});
    return true;
}
bool hands66(const Rig64&,float& l,float& r){
    if(w.interfere)++w.writes;
    if(!w.hands)return false;
    l=w.left;r=w.right;return true;
}
void release(){}
unsigned long changes(){return w.writes;}
unsigned long calls(){return w.visits;}
}

namespace shadePose {
void report64(){}
void report29(){}
unsigned resetRequests29(){return 0;}
bool known29(const Ped&,int,const Pair63&,Rig64&){return false;}
bool retain29(const Ped&,const Pair63&,const Rig64&,int){return false;}
void forget29(int){}
bool enable64(const Pair63& p,const Rig64& r){
    if(!w.enable||!r.matched||!validMotion(p))return false;
    w.story=r.inScene78;w.hold=r.photoReady;
    if(w.story)CHECK(!r.start67&&w.cut);
    if(w.deliver){
        ++w.visits;
        if(w.follow){w.delivered=p.high;w.hasDelivered=true;}
    }
    return true;
}
}
namespace game {
int lead(){return mock::w.lead;}
Ped me(){return mock::w.actor;}
Ped basePed(){return me();}
bool transformed(){return false;}
uint64_t modelOf(Ped p){return mock::actorWorld(p).model;}
}
namespace PED {
bool IS_PED_MALE(Ped p){return mock::actorWorld(p).lead==1;}
bool IS_PED_RAGDOLL(Ped p){return mock::actorWorld(p).ragdoll710;}
bool IS_PED_SWIMMING(Ped p){return mock::actorWorld(p).swim710;}
bool IS_PED_DIVING(Ped p){return mock::actorWorld(p).dive710;}
}
namespace STREAMING {bool IS_PLAYER_SWITCH_IN_PROGRESS(){return mock::switching;}}
namespace PERSCHAR {
int VI_GET_PERSISTENT_CHARACTER(int id){return id;}
Ped _GET_PERSCHAR_PED_INDEX(int a){
    if(!mock::dual&&a!=mock::w.lead)return Ped{};
    auto& x=(a!=mock::w.lead)?mock::other:mock::w;
    return x.badId?Ped{}:x.actor;}
}
namespace MISC {
int GET_GAME_TIMER(){return mock::w.frozen?71000:int(mock::w.time*1000.);}
float GET_FRAME_TIME(){return mock::w.stillStep?0.f:.016f;}
}
namespace AUDIO {bool _0x5729033625EDA6F2(){return mock::w.cut;}}
namespace CAM {
bool IS_SCREEN_FADED_OUT(){return mock::w.faded;}
bool IS_CINEMATIC_CAM_RENDERING(){return mock::w.cinema;}
bool IS_GAMEPLAY_CAM_RENDERING(){return mock::w.visible;}
}
namespace wearlook {bool active(){return false;}bool anyOn(){return false;}}
namespace jobs {bool busy(){return false;}const char* current(){return "";}}
namespace i18n {std::string language(){return "en";}}
namespace vh {template<class T>T invoke(int,int a){return T(mock::dual&&a!=mock::w.lead?mock::other.outfit:mock::w.outfit);}}
namespace ui {
struct Row{
    std::string name;
    std::function<void()> fn;
    float* value=nullptr;
    bool noSave=false;
};
struct Menu{
    std::vector<Row> items;
    Menu& action(const char*,const char*,std::function<void()> fn){items.push_back({"",fn});return *this;}
    Menu& val(std::function<std::string()> fn){CHECK(!fn().empty());return *this;}
    Menu& real(const char*,float* p,float low,float high,float step,const char* fmt,const char*,std::function<void()> fn){
        CHECK(p&&*p>=low&&*p<=high&&step==(items.size()==7?1.f:.5f)&&std::string(fmt)==(items.size()==7?"%.1f°":"%.1f mm"));
        items.push_back({"",fn,p});return *this;
    }
    Menu& noSave(){items.back().noSave=true;return *this;}
    Menu& saveAs(std::string n){items.back().name=n;return *this;}
    void adjust(int index,float value){*items.at(index).value=value;items.at(index).fn();}
};
}
namespace metaped {
struct Worn {uint32_t item=0,cat=0;uint64_t def=0;PieceKey key;int keyAt=-1;};
bool canWear(std::string*){return true;}
int bodyGender(Ped){return 0;}
bool worn(Ped p,std::vector<Worn>* items,std::string*){
    auto& w=mock::actorWorld(p);
    items->push_back({w.scalp,0x864B03AEu});
    if(w.twoHair)items->push_back({w.scalp+1,0x864B03AEu});
    if(w.aux)items->push_back({w.aux,0x83258230u});
    if(w.hat)items->push_back({70,0x9925C067u});
    if(w.pos!=mock::Pos::absent){
        items->push_back({w.glass,w.rawCat79});
        if(w.ambiguous)items->push_back({w.glass+1,0xD49A5421u});
    }
    return true;
}
}
bool g_keep=false;
constexpr int kJason=1,kLucia=0,kGetOutfit=10;
bool alive(Ped p){return p!=0;}
int lastLook(Ped p){return mock::actorWorld(p).look;}
namespace shadePose {uint64_t clock67(){return uint64_t(1000*mock::w.time);}void report67(){}}
namespace PLAYER { bool IS_PLAYER_FREE_AIMING(int){return false;} }
namespace PED {
bool IS_PED_IN_ANY_VEHICLE(Ped,int,int,int){return mock::w.vehicle;}
bool IS_PED_ON_FOOT(Ped){return true;}
bool IS_PED_SHOOTING(Ped){return mock::w.shooting718;}
bool IS_PED_IN_MELEE_COMBAT(Ped){return mock::w.melee718;}
bool IS_PED_CLIMBING(Ped){return false;}
bool IS_PED_JUMPING(Ped){return false;}
bool IS_PED_FALLING(Ped){return false;}
bool IS_PED_RUNNING_MOBILE_PHONE_TASK(Ped,int){return mock::w.phone;}
}
namespace TASK { bool IS_PED_SPRINTING(Ped){return false;} }
namespace ENTITY {float GET_ENTITY_SPEED(Ped){return 0;}}
#include "source/src/lens_partner.h"
#include "source/src/lens_slots.h"
namespace shadePose {
bool observePartner(const Ped& p,Frame& f){
    CHECK(mock::dual&&p==mock::other.actor&&p!=mock::w.actor);
    std::swap(mock::w,mock::other);
    const auto ok=observe(f);
    std::swap(mock::w,mock::other);return ok;
}
bool enableScenePrimary(const Ped& p,const Pair63& c,const Rig64& r){
    CHECK(r.inScene78&&!r.start67&&p==w.actor);
    return enable64(c,r);
}
bool enablePartner(const Ped& p,const Pair63& c,const Rig64& r){
    auto& o=mock::other;
    CHECK(mock::dual&&p==o.actor&&p!=mock::w.actor&&!r.start67&&r.matched);
    CHECK(!o.hat&&o.pos!=Pos::absent&&o.lead!=mock::w.lead&&validMotion(c));
    if(!o.enable)return false;
    o.story=r.inScene78;o.hold=r.photoReady;
    if(o.story)CHECK(!r.start67&&w.cut);
    mock::otherOn=true;
    if(o.deliver){
        ++mock::otherCalls;
        if(!o.hasDelivered||!at68(o.delivered,c.high))++mock::otherWrites;
        o.delivered=c.high;o.hasDelivered=true;o.pos=c.high.p[0]>.06f?Pos::high:Pos::nose;
    }
    return true;
}
void releasePartner(){mock::otherOn=false;}
unsigned long partnerCalls(){return mock::otherCalls;}
unsigned long partnerWrites(){return mock::otherWrites;}
}
struct CatCategory { const char* name; int group; const char* male; const char* female; };
// gender 0 any, 1 male, 2 female; flags: 1 locked behind progress, 2 an award, 4 never sold, 8 story only (0.11.0)
// parts: the category whose body places and MetaPed parts the piece has (its game type). The 0.11.0 audit lists some
// pieces under a better category (leggings the game files as pants); they still take off and replace what their type does.
struct CatItem { uint32_t id; uint16_t cat; uint16_t name, variant; uint8_t gender, flags; uint16_t parts; };
// Customization outside the catalog (0.11.0): MetaPed pieces from the game's kit table and Jason's and Lucia's story
// outfit sets, put on the live look by key (item, pack), and the phone cases (inventory items in the phone's slot).
struct ExtraItem { uint32_t item, pack; int16_t cat; uint16_t name, variant; uint8_t gender, kind; };
enum : uint8_t { kExtraStory = 1, kExtraKit = 2, kExtraPhone = 3 };
enum : uint8_t { kFlagLocked = 1, kFlagAward = 2, kFlagUnsold = 4, kFlagStory = 8, kFlagNever = 16 };
#include "source/src/wardrobe_catalog.inc"
#include "source/src/warm_window.h"
namespace bodyshape {
shadeWarm::WarmWindow startup;
void hintSelectedPair(double now,bool selected){startup.begin(now,selected);}
}
#include "source/src/glasses.inc"
namespace harness {
using namespace shadesUp;
using mock::w;using mock::Pos;
double dt=.1;
void play(Pos p,double seconds,float l=460,float r=410){
    w.pos=p; w.left=l;w.right=r;
    for(int i=0;i<int(std::ceil(seconds/dt));++i){
        w.time+=dt;
        tick(w.time);
    }
}
struct CaseHair69 {uint32_t id;int lead,profile;};
static const CaseHair69 styles[]={
    {0xFBE074E4u,0,2},
    {0xB54C9127u,1,2},
    {0xFBBF3287u,1,1},
    {0x0AD3D798u,1,1},
    {0x8EFB448Au,1,2},
    {0x3CF07332u,1,2},
    {0x935C3E48u,0,2},
    {0x98834A42u,1,1},
    {0x1037C777u,1,1},
    {0x69D7CBBDu,0,1},
    {0x9A1FF76Au,1,2},
    {0xE6A55669u,1,2},
    {0xAB8F7BDDu,1,2},
    {0x29C6BDA7u,1,1},
    {0x3F0A22D4u,1,2},
    {0x7C47AE26u,1,1},
    {0xD3EC9FE9u,0,1},
    {0x685F13E9u,1,2},
    {0x597B4E72u,1,1},
    {0x2F59D6C2u,0,1},
    {0xB3D8A9A3u,1,1},
    {0x684BD597u,1,2},
    {0xC095A5D1u,1,2},
    {0xA4C2048Eu,1,1},
    {0xC128C443u,1,1},
    {0x6D1EE72Fu,1,1},
    {0xE8CB50F5u,0,1},
    {0xB5C4CB2Au,1,1},
    {0x28D014D8u,1,2},
    {0x07F3877Bu,0,2},
    {0xFA00B62Eu,0,2},
    {0x1D013211u,0,1},
    {0x1DB87671u,1,1},
    {0x6324C736u,1,1},
    {0xAE3555CFu,0,1},
    {0x78A96960u,0,1},
    {0x5063C02Au,0,2},
    {0x4C3B26B0u,0,2},
    {0x43376406u,1,1},
    {0x450D4ACAu,1,1},
    {0x2EE74408u,1,1},
    {0xCC9F8AB2u,1,1},
    {0x9A08DDDEu,1,1},
    {0xF95F2035u,0,1},
    {0xB82FE78Du,0,2},
    {0xDB36E947u,0,1},
    {0x8BB23C23u,1,2},
    {0x877BA630u,0,1},
    {0xBD0EE48Cu,0,1},
    {0x41DD638Cu,0,1},
    {0x1E259C1Du,0,1},
    {0x304FC071u,0,1},
    {0xEBF192E4u,1,1},
    {0x282B1106u,1,1},
    {0x7D4F9F5Eu,1,2},
    {0xC176C4E7u,1,1},
    {0x6DECE159u,1,2},
    {0x1FD12783u,1,2},
    {0x0A04CD26u,0,2},
    {0x27CB6724u,0,1},
    {0x963F2722u,1,2},
    {0x5437DE07u,1,1},
    {0x8BFE8FC2u,0,1},
    {0xA0803A27u,1,1},
    {0xDBF7CD16u,1,2},
    {0xEDF796F8u,1,1},
    {0x8092D98Eu,0,1},
    {0x0666CDA6u,1,1},
    {0x5FF9F58Bu,1,1},
    {0xE1040419u,1,2},
    {0x7605D5AEu,1,1},
    {0x254BC70Bu,0,1},
    {0x755EAF1Bu,1,2},
    {0x75E3010Bu,0,2},
    {0xDD5B5249u,0,1},
    {0xCC198669u,0,1},
    {0x96AA2F0Du,0,1},
    {0xE2FDC745u,0,2},
    {0xFE4ADA00u,0,1},
    {0x0ED3B80Bu,0,1},
    {0xD710692Au,1,1},
    {0xCCE8414Eu,1,1},
    {0x448D8E9Bu,1,2},
    {0x4D45DDC3u,1,2},
    {0xA5E30DC0u,1,1},
    {0xCF1D6034u,1,1},
    {0x34540D68u,1,2},
    {0x4C4ECAE2u,1,2},
    {0x8B49EECCu,1,2},
    {0xCDB118A2u,0,2},
    {0x24100908u,1,1},
    {0x655EF880u,0,1},
    {0xC0C178E0u,0,1},
    {0xB85B7B98u,0,1},
    {0xC803C0B1u,0,2},
    {0xC81A2FCBu,1,1},
    {0xBF9D1D54u,0,1},
    {0x645AA814u,1,1},
    {0x04978C49u,0,1},
    {0x4BCCDD45u,1,1},
    {0xD037834Bu,0,2},
    {0x59A58B7Fu,0,2},
    {0xFDC422D2u,0,2},
    {0xC3AEC1FAu,1,1},
    {0x8F9032D6u,0,1},
    {0x1B4DBFC8u,0,2},
    {0x79C707CFu,0,2},
    {0xAE3D0233u,1,2},
    {0xF002201Bu,1,2},
    {0xF2DD4D8Du,0,2},
    {0xD4D9B2D2u,1,2},
    {0x63B962EEu,1,1},
    {0xD6B0B4D1u,1,2},
    {0x73DC9FB7u,1,2},
    {0xE13B8318u,1,1},
    {0x3A9D2AD2u,1,1},
    {0x08B64701u,1,1},
    {0x19D15847u,1,2},
    {0x52AA6880u,1,2},
    {0x57DCA7C7u,0,1},
    {0xACBF2958u,0,1},
    {0x8FEDD572u,1,1},
    {0x99B2E8FCu,1,1},
    {0x07AC3411u,1,2},
    {0x30D31103u,1,1},
    {0x0099FBBCu,0,1},
    {0xE5AC8E82u,1,2},
    {0x25C88D91u,1,1},
    {0x6A8A0AABu,1,1},
    {0xFC9EBB2Eu,1,1},
    {0x6291E9E3u,1,2},
    {0x55EA8B7Bu,1,1},
    {0x30E2175Cu,1,1},
    {0x317DA28Bu,1,1},
    {0x61ADDDBEu,0,1},
    {0x49424D94u,1,1},
    {0x1DF8FC92u,1,1},
    {0xE177AC06u,0,2},
    {0x43404776u,1,2},
    {0x99F3DAD5u,1,2},
    {0xE2E1E38Bu,1,2},
    {0xE8159104u,1,1},
    {0xD8C4D7B9u,1,1},
    {0x32E4D122u,0,2},
    {0xAE893A57u,1,1},
    {0xD5CE1398u,0,1},
    {0xF37F3A4Bu,0,1},
    {0x9321322Fu,0,1},
    {0xAEF8B93Eu,1,2},
    {0xF627EE5Cu,0,2},
    {0xFC0BF729u,0,2},
    {0xB213371Au,0,2},
    {0xCAD7DF59u,0,2},
    {0xE77F53FCu,1,2},
    {0xC973CDF1u,1,1},
    {0xA0FB660Au,1,1},
    {0x4FB4048Fu,1,1},
    {0x3B76E107u,1,1},
    {0x090CCD62u,0,1},
    {0xBF6FF707u,0,1},
    {0xA21A9B35u,1,1},
    {0x02A9C05Cu,1,1},
    {0x481CCFC9u,1,1},
    {0x8FA094EFu,0,1},
    {0xBD5DE29Fu,0,1},
    {0xC3B55DBDu,1,1},
    {0x8F1EA0DAu,0,1},
    {0x56D3EE57u,1,1},
    {0xDEEA2F5Cu,0,1},
    {0xE5B081A3u,0,1},
    {0x4C940760u,0,1},
    {0xF1CC5E21u,0,1},
    {0x140A2F46u,0,1},
    {0xA67523E5u,0,1},
    {0x3BFACEDAu,0,1},
    {0x29BD2A5Fu,0,1},
    {0x59A05B59u,0,1},
    {0xC25487C9u,1,1},
    {0xC8C8B6D7u,1,1},
    {0x89D3BD7Cu,1,1},
    {0x1A13788Bu,0,1},
    {0xE69792B9u,0,1},
    {0xF83D3604u,0,1},
    {0x4DC45C70u,1,1},
    {0xD7C5362Au,1,2},
    {0x2049FB9Cu,1,1},
    {0xA4058799u,1,1},
    {0x3697B067u,1,2},
    {0xD86ED7CBu,1,2},
    {0x5042810Fu,1,1},
    {0xDB488B59u,1,2},
    {0xCFAEF1BAu,0,1},
    {0xA16F66BCu,1,1},
    {0x88EB8E49u,0,1},
    {0x33C163F6u,0,1},
    {0x08FE0E70u,0,1},
    {0x36DAEACEu,0,1},
    {0x8F309024u,1,1},
    {0xEAC54D48u,0,2},
    {0x2800EF5Au,1,2},
    {0x96D13416u,0,1},
    {0x8513909Bu,0,1},
    {0x866E9471u,0,1},
    {0xCD6EA270u,0,1},
    {0x947D308Eu,0,1},
    {0xC03607FFu,0,1},
    {0x419FFB4Eu,0,1},
    {0x0776D216u,1,2},
    {0x9AB945D0u,0,2},
    {0x1435EDB4u,0,1},
    {0x78A8F1D5u,1,2},
    {0x5B6E6FF1u,1,1},
    {0xAB945CBEu,1,1},
    {0x990817B3u,0,2},
    {0x89A8D826u,0,2},
    {0x5B0C7950u,1,2},
    {0x4FDCECF8u,1,2},
    {0x0C517518u,0,1},
    {0x0532D9D4u,0,1},
    {0x211EC1B3u,1,2},
    {0xE2796878u,0,1},
    {0xA6BEB8F3u,0,1},
    {0xDF486839u,0,2},
    {0xD5DC5561u,0,2},
    {0x1A89F2EAu,1,2},
    {0x9121FB18u,0,1},
    {0x4471CC0Fu,1,2},
    {0x16C26E5Du,1,1},
    {0xCF536098u,1,1},
    {0xA5B50D5Cu,1,1},
    {0x90C24643u,1,2},
    {0xFF092F84u,1,1},
};

using namespace shadePose;
void resetPlugin(){
    nativeActor718={};motion710={};photoGate76={};photoHold76=false;scene78=false;
    companion75={};mock::otherOn=false;
    loaded=false;pending64=want64=-1;live={};settings={};editor={};
    prefs[0]=prefs[1]={};high64[0]=high64[1]=true;
    lastUser=-10;next64=waitUntil64=0;gestureEnabled67=true;
}
void init(int id,double hz){
    mock::dual=mock::switching=false;mock::otherCalls=mock::otherWrites=0;
    mock::scenario=id;mock::rate=hz;dt=1./hz;
    w=mock::World{};w.follow=true;util::disk.clear();resetPlugin();
}
void raiseNow(){
    play(Pos::nose,.4);
    key();CHECK(pending64==w.lead);
    play(Pos::high,2.3);
    CHECK(live.acquired&&live.confirmed&&pending64==-1&&high64[w.lead]);
    CHECK(editor.hair==w.scalp&&editor.lead==w.lead);
}
void verify(int kind,float u,float f,float tilt=0){
    CHECK(editor.kind==kind&&editor.up==u&&editor.front==f&&editor.tilt==tilt);
    CHECK(live.confirmed&&pending64<0&&at68(w.delivered,anchor(mountFor(w.lead,kind),{int(u*2),int(f*2),int(tilt*2)})));
}
void filecheck(const std::string& k,const std::string& v){
    util::Ini disk;CHECK(disk.load(fitFile()));CHECK(disk.get(k)==v);
}
void external(const std::string& k,const std::string& v){
    util::Ini disk;disk.load(fitFile());disk.seti("format",1);disk.set(k,v);
    util::disk[fitFile()]=disk.kv;
}
void catalogTests79(){
    size_t regular=0,extra=0;
    for(const auto& c:kItems){
        CHECK(eyewear79(c.id)==(c.cat==20&&c.parts==20));
        if(c.cat==20)++regular;
    }
    for(const auto& c:kExtras){
        CHECK(eyewear79(c.item)==(c.cat==20&&c.kind==kExtraKit));
        if(c.cat==20)++extra;
    }
    CHECK(regular==333&&extra==251&&!eyewear79(0));
    auto pick=[](std::vector<metaped::Worn> list)->uint32_t{
        View v;resolve79(v,list);v.gear.finish();
        return !v.hat&&primary64(v.eyes)?v.eyes.front().item:0u;
    };
    constexpr uint32_t a=0x30860462u,b=0x59EEAAB9u,unknown=0xDEAD0410u,slot=0xD49A5421u;
    for(const auto& c:kItems)if(c.cat==20)CHECK(pick({{c.id,unknown}})==c.id);
    for(const auto& c:kExtras)if(c.cat==20)CHECK(pick({{c.item,0}})==c.item);
    CHECK(!pick({})); CHECK(!pick({{0,slot},{12345,unknown}}));
    CHECK(!pick({{a,unknown},{b,unknown}})); CHECK(!pick({{a,slot},{b,slot}}));
    CHECK(!pick({{a,0x864B03AEu}})); CHECK(!pick({{a,0x83258230u}}));
    CHECK(!pick({{a,unknown},{b,0x9925C067u}}));
    CHECK(pick({{a,unknown},{a,0}})==a);
    CHECK(pick({{0,slot},{b,unknown}})==b);
    CHECK(pick({{a,unknown},{b,slot}})==b);
    CHECK(pick({{b,unknown},{111,slot}})==111);
    metaped::Worn wrong{a,unknown};wrong.keyAt=1;wrong.key.lo=b;
    CHECK(!pick({wrong}));wrong.key.lo=a;CHECK(pick({wrong})==a);
    for(double hz:{24.,30.,60.,120.,165.}){
        // Jason's Black Square Shades, observed 2026-12-16. The old pair
        // must not control the new one before a new manual request.
        init(79,hz);w.scalp=0xB54C9127u;
        raiseNow();CHECK(prefs[1].item==a);
        w.glass=0x3E2AB6EFu;w.rawCat79=0xAA762282u;
        w.hasDelivered=false;play(Pos::nose,1.);
        CHECK(!live.acquired&&prefs[1].item==a);
        CHECK(!lens(w.rawCat79)&&!pick({{12345,w.rawCat79}}));
        raiseNow();CHECK(live.item==w.glass&&prefs[1].item==w.glass);
        // A mount still on the forehead must agree with the raised rig.
        // Stale, contradictory bone and mount inputs must not move the frame.
        resetPlugin();play(Pos::nose,2.5);
        CHECK(!live.acquired&&prefs[1].item==w.glass&&high64[1]);
        play(Pos::high,1.6);
        CHECK(live.acquired&&live.item==w.glass&&prefs[1].item==w.glass);
        resetPlugin();w.hasDelivered=false;play(Pos::nose,2.5);
        CHECK(live.acquired&&live.item==w.glass&&prefs[1].item==w.glass&&high64[1]);
        init(79,hz);w.glass=b;w.rawCat79=unknown;w.scalp=0xB54C9127;
        raiseNow();CHECK(live.item==b&&prefs[1].item==b);
        play(Pos::absent,1.);key();CHECK(!live.acquired&&pending64==-1);
        init(79,hz);w.glass=a;w.rawCat79=0;w.hat=true;
        play(Pos::nose,.3);key();CHECK(!live.acquired&&pending64==-1);
        init(79,hz);w.glass=b;w.rawCat79=unknown;w.frame=false;
        play(Pos::nose,.3);key();play(Pos::nose,4.);CHECK(!live.acquired&&!w.saves);
    }
    puts("PASS R7.9: all 333 + 251 eyewear IDs, non-glasses, conflicting keys, slot priority, real mount required, 5 rates (mock).");
}
void startupAndFit(){
    init(5100,60);
    start64();
    auto& win=bodyshape::startup;
    CHECK(!win.phase);
    raiseNow();
    const auto state=util::disk;
    const auto tag=hair65::noseKey(1,w.model,w.glass,live.gear,live.rig);
    CHECK(!tag.empty()&&tag!=hair65::noseKey(0,w.model,w.glass,live.gear,live.rig));
    CHECK(tag!=hair65::noseKey(1,w.model,w.glass+1,live.gear,live.rig));
    auto style=live.gear;style.scalp^=1;
    CHECK(tag!=hair65::noseKey(1,w.model,w.glass,style,live.rig));
    style.ambiguous=true;
    CHECK(hair65::noseKey(1,w.model,w.glass,style,live.rig).empty());
    auto rig=live.rig;rig.parent++;
    CHECK(tag!=hair65::noseKey(1,w.model,w.glass,live.gear,rig));
    resetPlugin();start64();
    CHECK(win.phase==1);
    bool faded=false;
    unsigned count=0;
    auto step=[&](unsigned phase){++count;CHECK(faded&&phase==count);return true;};
    auto black=[&]{return faded;};
    const double t=w.time;
    win.advance(t+.3,true,black,step);
    CHECK(!count&&win.phase==1);
    faded=true;
    win.advance(t+.4,true,black,step);
    CHECK(!count);
    for(int j=0;j<4;++j)win.advance(t+.6+.3*j,true,black,step);
    CHECK(count==3&&!win.phase);
    win.begin(t,true);win.advance(t+10.,true,black,step);CHECK(!win.phase);
    win.begin(t,true);win.advance(t+.3,false,black,step);CHECK(!win.phase);
    win.begin(t,true);win.advance(t+.3,true,black,[](unsigned){return false;});CHECK(!win.phase);
    win.begin(t,true);store64();CHECK(!win.phase&&util::disk==state);
    util::Ini prefsFile;prefsFile.load(file64());
    prefsFile.seti("jason_raised",0);util::disk[file64()]=prefsFile.kv;
    resetPlugin();start64();CHECK(!win.phase);
    prefsFile.seti("jason_raised",1);prefsFile.set("jason","1234567Z");
    util::disk[file64()]=prefsFile.kv;
    resetPlugin();start64();CHECK(!win.phase);
    util::disk=state;

    auto point=shadePose::reference64().low;point.p[0]+=.001f;
    auto str=util::fmt("%.9g %.9g %.9g %.9g %.9g %.9g %.9g",point.p[0],point.p[1],point.p[2],
                       point.q[0],point.q[1],point.q[2],point.q[3]);
    shadePose::Point decoded;
    CHECK(hair65::decode(str,decoded)&&!hair65::decode(str+" junk",decoded));
    CHECK(!hair65::decode("1 2 3 0 0 0 1",decoded)&&!hair65::decode(std::string(181,'1'),decoded));
    for(int test=0;test<5;++test){
        resetPlugin();
        util::disk[L"mock/shades_up_native_fit.ini"]={{test==1?tag+"_other":tag,
            test==2?"broken":test==3?"0.030 0 0 0 0 0 1":test==4?"0 0 0 0 0 0 1":str}};
        const auto before=util::disk;
        play(Pos::high,1.);
        CHECK(live.acquired&&live.confirmed&&live.exact==(test==0||test==4));
        if(!test)CHECK(shadePose::millimetres(live.pair.low,point)<.001f);
        CHECK(before==util::disk);
    }
    puts("PASS saved-pair startup, fade-only preparation, cancellation, validated read-only nose fits.");
}

void release718(double hz){
    init(7181,hz);raiseNow();
    const auto previous=util::disk;
    key();play(Pos::high,.25);CHECK(live.rig.start67&&pending64==1);
    w.native718=true;play(Pos::moving,.25);const auto n=w.visits;
    CHECK(!live.acquired&&!live.rig.start67&&pending64<0&&high64[1]);
    play(Pos::moving,.35);CHECK(n==w.visits&&previous==util::disk);
    // End the *game-owned* move on the nose. The simulator had delivered
    // a lower target before yielding, so feed a matching bone and location.
    w.native718=false;play(Pos::nose,.32);play(Pos::high,.88);
    CHECK(live.confirmed&&high64[1]&&previous==util::disk);
    w.native718=true;play(Pos::moving,.32);
    CHECK(live.acquired&&live.confirmed&&!live.rig.start67&&pending64<0);
    const auto spontaneous=w.visits;
    play(Pos::moving,.35);
    CHECK(w.visits>spontaneous&&previous==util::disk&&high64[1]);
    w.native718=false;play(Pos::high,.85);CHECK(live.confirmed&&high64[1]);
    w.native718=true;key();CHECK(!live.acquired&&pending64<0&&previous==util::disk);
    w.native718=false;play(Pos::high,.9);CHECK(live.confirmed);
    for(int j=0;j<2;j++){
        init(7182+j,hz);play(Pos::nose,.4);
        w.shooting718=!j;w.melee718=j;
        key();CHECK(!live.rig.start67);
    }
}
void userTests(double hz){
    init(1,hz);ui::Menu m;rows(m);
    CHECK(m.items.size()==8&&m.items[5].noSave&&m.items[6].noSave&&m.items[7].noSave);
    CHECK(m.items[5].name=="Frame height"&&m.items[6].name=="Frame forward"&&m.items[7].name=="Frame tilt");
    auto close=anchor(1,defaults(1)),full=anchor(2,defaults(2));
    CHECK(std::abs(close.p[0]-.114722930f)<.0000001f&&std::abs(close.p[1]+.038960371f)<.0000001f);
    CHECK(std::abs(full.p[0]-.132392f)<.0000001f&&std::abs(full.p[1]+.033872f)<.0000001f);
    const auto braids=0x1037C777u,academy=0xB54C9127u;
    const std::string a="jason_1037C777",b="jason_B54C9127",c="lucia_1037C777";
    m.adjust(5,1.0f);CHECK(!w.saves);
    raiseNow();verify(1,0,0);
    auto low=live.pair.low;
    m.adjust(5,.5f);play(Pos::high,.5);verify(1,.5f,0);
    CHECK(millimetres(live.pair.low,low)<.0001f);
    m.adjust(6,-1.5f);play(Pos::high,.5);verify(1,.5f,-1.5f);filecheck(a,"1,0.5,-1.5,0.0");
    CHECK(editor.caption().find('*')!=std::string::npos);
    // Same class, different cut. A stale row callback must not write.
    auto saved=util::disk;w.scalp=0x02A9C05Cu;m.adjust(6,2);
    CHECK(util::disk==saved);play(Pos::high,1.3);verify(1,0,0);
    w.scalp=w.outfit=academy;play(Pos::high,1.3);verify(2,1,2.5f);
    m.adjust(6,3);play(Pos::high,.7);verify(2,1,3);
    filecheck(a,"1,0.5,-1.5,0.0");filecheck(b,"2,1.0,3.0,0.0");
    // External change while the original menu remains open.
    external(b,"2,1.5,4.0");play(Pos::high,1.2);verify(2,1.5f,4);
    external(b,"2,0.5,4.0");m.adjust(6,2.5f);play(Pos::high,.5);verify(2,.5f,2.5f);
    filecheck(b,"2,0.5,2.5,0.0");
    w.configOK=false;m.adjust(6,5.f);play(Pos::high,.5);verify(2,.5f,2.5f);w.configOK=true;
    for(auto invalid:{"2,1,","2,1.25,3","2,1,4xx","3,0,0","2,5,5","2,-3,2","1,nan,0","1,1,9","1,1,-4","1,inf,0","2,0,0,3.5","2,1,0,-13","2,1,0,12.5","2,1,0,-12.5","2,0,0,112","1,2,3,","2,1,2,0,1","2,0,0,nan","2,1,0,-0.25"}){
        external(b,invalid);play(Pos::high,1.2);m.adjust(5,1);verify(2,.5f,2.5f);filecheck(b,invalid);
    }
    external(b,"2,0.5,2.5");play(Pos::high,1.5);
    m.items[4].fn();play(Pos::high,.5);verify(2,1,2.5f);filecheck(b,"");filecheck(a,"1,0.5,-1.5,0.0");
    m.items[3].fn();play(Pos::high,.5);verify(1,0,0);
    m.items[4].fn();play(Pos::high,.5);verify(2,1,2.5f);
    w.scalp=braids;play(Pos::high,1.5);verify(1,.5f,-1.5f);
    resetPlugin();play(Pos::high,1.6);verify(1,.5f,-1.5f);
    key();CHECK(live.rig.start67);play(Pos::nose,2.2);CHECK(live.confirmed&&!high64[1]&&editor.lead==-1);
    CHECK(at68(w.delivered,reference64().low));saved=util::disk;m.adjust(5,.5f);CHECK(util::disk==saved);
    w.glass++;w.hasDelivered=false;w.outfit=0;raiseNow();verify(1,.5f,-1.5f);
    w.lead=0;w.model=12345;w.actor++;w.hasDelivered=false;raiseNow();verify(1,0,0);
    m.adjust(5,2);play(Pos::high,.5);verify(1,2,0);filecheck(c,"1,2.0,0.0,0.0");filecheck(a,"1,0.5,-1.5,0.0");
    m.items[4].fn();play(Pos::high,.5);verify(1,0,0);filecheck(a,"1,0.5,-1.5,0.0");filecheck(c,"");
    saved=util::disk;w.hat=true;m.adjust(5,.5f);play(Pos::high,.8);CHECK(util::disk==saved&&!live.acquired);
    w.hat=false;w.twoHair=true;play(Pos::high,1.5);m.adjust(6,1);CHECK(util::disk==saved&&!live.acquired);
    w.twoHair=false;w.ambiguous=true;play(Pos::high,1.2);CHECK(!live.acquired);
    w.ambiguous=false;w.outfit=0x12345678u;w.look=4;play(Pos::high,1.2);CHECK(live.confirmed&&util::disk==saved);
    w.look=-1;w.outfit=0;play(Pos::high,1.5);verify(1,0,0);
    m.items[2].fn();play(Pos::high,1);CHECK(!prefs[0].enabled&&!live.acquired);
    init(2,hz);w.vehicle=true;play(Pos::nose,.5);key();CHECK(live.rig.start67==0);play(Pos::high,1.2);verify(1,0,0);
    init(3,hz);w.deliver=false;play(Pos::nose,.5);key();play(Pos::high,4.3);CHECK(!prefs[1].enabled&&!live.acquired);
    init(4,hz);play(Pos::nose,.5);key();play(Pos::high,.25);w.hat=true;play(Pos::high,1.5);
    CHECK(pending64==-1&&!live.acquired&&!prefs[1].enabled);
    init(5,hz);w.scalp=academy;w.outfit=academy;raiseNow();verify(2,1,2.5f);
    m.adjust(5,2);m.adjust(6,-2.f);play(Pos::high,1);verify(2,2,-2.f);
    key();play(Pos::nose,2.4);CHECK(!high64[1]&&at68(w.delivered,reference64().low));
    m.items[1].fn();key();CHECK(!live.rig.start67);play(Pos::high,.9);verify(2,2,-2.f);
}
void extremes(){
    init(71,60);
    const auto braids=0x1037C777u,academy=0xB54C9127u;
    external("jason_1037C777","1,-2.0,8.0");
    external("jason_B54C9127","2,4.0,-3.0");
    raiseNow();verify(1,-2,8);
    for(int k=0;k<10;k++){
        w.scalp=w.outfit=academy;play(Pos::high,1.2);verify(2,4,-3);
        w.scalp=w.outfit=braids;play(Pos::high,1.2);verify(1,-2,8);
    }
    ui::Menu m;rows(m);
    m.adjust(5,4);play(Pos::high,.5);verify(1,4,8);
    m.adjust(6,-3);play(Pos::high,.5);verify(1,4,-3);
    m.adjust(5,-2);play(Pos::high,.5);verify(1,-2,-3);
    m.adjust(6,8);play(Pos::high,.5);verify(1,-2,8);
    resetPlugin();play(Pos::high,1.3);verify(1,-2,8);
    w.scalp=w.outfit=academy;
    // Lower immediately on a still-raised frame from the opposite profile.
    gestureEnabled67=false;key();play(Pos::nose,1.2);
    CHECK(live.confirmed&&!high64[1]&&at68(w.delivered,reference64().low));
    key();play(Pos::high,1.1);verify(2,4,-3);
    m.adjust(6,8);play(Pos::high,.6);verify(2,4,8);
    key();play(Pos::nose,1.1);CHECK(live.confirmed&&!high64[1]);
    key();play(Pos::high,1.1);verify(2,4,8);
    m.items[4].fn();play(Pos::high,.5);verify(2,1,2.5f);
    filecheck("jason_1037C777","1,-2.0,8.0,0.0");
    puts("PASS both extreme axes, cross-profile switches, immediate lowering, hot reload and local reset.");
}
float dotAngleDelta(Point p,Point base){
    float inv[]={-base.q[0],-base.q[1],-base.q[2],base.q[3]},d[4];
    multiply64(p.q,inv,d);CHECK(std::abs(d[0])<.00001f&&std::abs(d[1])<.00001f);
    return 114.591559f*std::atan2(d[2],d[3]);
}
void angles(){
    init(72,60);
    ui::Menu m;rows(m);
    const std::string braids="jason_1037C777",academy="jason_B54C9127";
    external(braids,"1,-2.0,8.0");
    external(academy,"2,4.0,-3.0,3.0");
    raiseNow();verify(1,-2,8);
    auto before=w.delivered;
    CHECK(editor.tilt==0.f);
    for(int n=-24;n<=24;n+=2){
        m.adjust(7,.5f*n);play(Pos::high,.6);verify(1,-2,8,.5f*n);
        CHECK(millimetres(w.delivered,before)<.0001f);
        CHECK(std::abs(degrees(w.delivered,before)-std::abs(.5f*n))<.08f);
        CHECK(std::abs(dotAngleDelta(w.delivered,before)-n*.5f)<.001f);
    }
    filecheck(braids,"1,-2.0,8.0,12.0");
    resetPlugin();play(Pos::high,1.4);verify(1,-2,8,12);
    key();play(Pos::nose,2.4);CHECK(at68(w.delivered,reference64().low));
    key();play(Pos::high,2.4);verify(1,-2,8,12);
    m.adjust(7,-12.f);play(Pos::high,.6);verify(1,-2,8,-12);
    external(braids,"1,-2.0,8.0,-1.5");play(Pos::high,1.2);verify(1,-2,8,-1.5f);
    m.adjust(7,-3);play(Pos::high,.5);verify(1,-2,8,-3);
    w.scalp=w.outfit=0xB54C9127u;play(Pos::high,1.5);verify(2,4,-3,3);
    filecheck(braids,"1,-2.0,8.0,-3.0");
    m.adjust(7,-12);play(Pos::high,.6);verify(2,4,-3,-12);
    resetPlugin();play(Pos::high,1.3);verify(2,4,-3,-12);
    key();play(Pos::nose,2.3);CHECK(at68(w.delivered,reference64().low));
    key();play(Pos::high,2.3);verify(2,4,-3,-12);
    m.adjust(7,12);play(Pos::high,.6);verify(2,4,-3,12);
    m.adjust(7,3);m.adjust(6,8);play(Pos::high,.6);verify(2,4,8,3);
    resetPlugin();play(Pos::high,1.4);verify(2,4,8,3);
    external(academy,"2,1.5,2.5,-2.0");play(Pos::high,1.3);verify(2,1.5f,2.5f,-2);
    m.adjust(5,1);play(Pos::high,.5);verify(2,1,2.5f,-2);
    key();play(Pos::nose,2.3);CHECK(at68(w.delivered,reference64().low));
    key();play(Pos::high,2.3);verify(2,1,2.5f,-2);
    m.adjust(7,0);play(Pos::high,.6);verify(2,1,2.5f);filecheck(academy,"");
    w.scalp=w.outfit=0x1037C777u;play(Pos::high,1.2);verify(1,-2,8,-3);
    w.glass++;w.hasDelivered=false;raiseNow();verify(1,-2,8,-3);
    w.lead=0;w.actor++;w.hasDelivered=false;w.outfit=0;raiseNow();verify(1,0,0);
    m.adjust(7,-1);play(Pos::high,.5);verify(1,0,0,-1);
    filecheck("lucia_1037C777","1,0.0,0.0,-1.0");filecheck(braids,"1,-2.0,8.0,-3.0");
    m.items[4].fn();play(Pos::high,.6);verify(1,0,0);
    external(braids,"1,-2.0,-3.0,-12.0");
    int records=0;
    for(int k:{1,2})for(int h=-4;h<=8;++h)for(int f=-6;f<=16;++f)for(int a=-24;a<=24;++a){
        if(a%2&&std::abs(a)>6)continue;
        ++records;
        Fit test{k,{h,f,a}},out;
        const auto encoded=encodeFit(test);CHECK(decodeFit(encoded,out)&&encoded==encodeFit(out));
    }
    CHECK(records==18538);
    puts("PASS 18538 fit records (14950 menu and 3588 legacy), signed 1-degree changes, reload and external edits, reset, actor and hair isolation.");
}
void lucia74(double hz){
    init(740,hz);
    const uint32_t curl=0xCAD7DF59,close=0x1D013211;
    const auto fullGrid=mountFor(0,2),closeGrid=mountFor(0,1);
    const auto natural=baseFor(fullGrid);
    const auto buzz=baseFor(closeGrid);
    CHECK(fullGrid==4&&closeGrid==3);
    CHECK(std::abs(buzz.high.p[0]-.101643533f)<1e-8f&&std::abs(buzz.high.p[1]+.040534724f)<1e-8f);
    CHECK(std::abs(buzz.high.q[2]+.377328277f)<1e-6f);
    CHECK(std::abs(buzz.low.p[0]+.001468320f)<1e-8f);
    CHECK(millimetres(natural.high,buzz.high)>9.8f);
    CHECK(mountFor(1,1)==1&&mountFor(1,2)==2&&closeGrid>2&&fullGrid>2);
    CHECK(millimetres(anchor(2,defaults(2)),natural.high)>20);
    CHECK(std::abs(natural.high.p[0]-.111485608f)<1e-8f&&std::abs(natural.high.p[1]+.039871898f)<1e-8f);
    CHECK(std::abs(natural.high.p[2]+.000031560f)<1e-8f);
    CHECK(std::abs(natural.low.p[0]+.001362319f)<1e-8f&&std::abs(natural.low.p[1]+.002158154f)<1e-8f);
    CHECK(std::abs(natural.high.q[2]+.381121784f)<1e-6f&&std::abs(natural.high.q[3]-.924524784f)<1e-6f);
    CHECK(millimetres(natural.low,reference64().low)>5.f);
    CHECK(hair65::catalog69(0,curl)==2&&hair65::catalog69(0,close)==1);
    w.lead=0;w.model=0x6B13B6B43F959856ull;w.glass=0x7C0F552B;w.scalp=curl;w.pair=natural;
    ui::Menu m;rows(m);
    util::disk[fitFile()]={{"format","2"},{"jason_1037C777","1,1.0,0.0,2.0"}};
    util::disk[file64()]={{"lucia","7C0F552B"},{"lucia_on","1"},{"lucia_raised","1"},
                          {"jason","30860462"},{"jason_on","1"},{"jason_raised","1"}};
    // Start from the temporary raised override, as during an active game upgrade.
    w.hasDelivered=true;w.delivered=anchor(1,{6,-1,-6});
    play(Pos::high,1.4);verify(2,0,0,0);
    CHECK(at68(w.delivered,natural.high)&&at68(live.pair.low,natural.low));
    CHECK(editor.caption().find('*')==std::string::npos);
    key();play(Pos::nose,2.2);CHECK(at68(w.delivered,natural.low)&&!high64[0]);
    key();play(Pos::high,2.2);verify(2,0,0);
    m.adjust(5,4);m.adjust(6,8);m.adjust(7,-12);play(Pos::high,.8);verify(2,4,8,-12);
    CHECK(std::abs(w.delivered.p[0]-.115485608f)<1e-7f);
    CHECK(std::abs(w.delivered.p[1]+.031871898f)<1e-7f);
    CHECK(std::abs(dotAngleDelta(w.delivered,natural.high)+12)<.001f);
    resetPlugin();play(Pos::high,1.3);verify(2,4,8,-12);
    m.items[3].fn();play(Pos::high,1.2);verify(1,0,0);
    m.items[3].fn();play(Pos::high,1.2);verify(2,0,0);
    CHECK(at68(w.delivered,natural.high));
    m.adjust(5,-2);m.adjust(6,-3);m.adjust(7,12);play(Pos::high,.6);verify(2,-2,-3,12);
    filecheck("lucia_CAD7DF59","2,-2.0,-3.0,12.0");filecheck("format","2");
    w.scalp=close;w.pair=baseFor(closeGrid);play(Pos::high,1.4);verify(1,0,0);
    CHECK(at68(w.delivered,w.pair.high)&&at68(live.pair.low,w.pair.low));
    key();play(Pos::nose,2.3);CHECK(at68(w.delivered,buzz.low)&&!high64[0]);
    resetPlugin();w.delivered=reference64().low;play(Pos::nose,1.4);
    CHECK(at68(w.delivered,buzz.low)&&live.confirmed);
    key();play(Pos::high,2.4);verify(1,0,0);CHECK(at68(w.delivered,buzz.high));
    m.adjust(5,1.5f);play(Pos::high,.8);verify(1,1.5f,0);
    w.scalp=curl;w.pair=natural;play(Pos::high,1.4);verify(2,-2,-3,12);
    w.glass++;w.hasDelivered=false;raiseNow();verify(2,-2,-3,12);
    m.items[4].fn();play(Pos::high,.8);verify(2,0,0);
    CHECK(at68(w.delivered,natural.high));filecheck("lucia_CAD7DF59","");
    filecheck("lucia_1D013211","1,1.5,0.0,0.0");
    filecheck("jason_1037C777","1,1.0,0.0,2.0");
    w.lead=1;w.actor++;w.model=0xFBF1DAE41545B75Dull;w.pair=reference64();
    w.glass=0x30860462;w.scalp=0x1037C777;w.hasDelivered=false;play(Pos::high,1.2);
    verify(1,1,0,2);CHECK(at68(live.pair.low,w.pair.low));
    w.scalp=0xB54C9127;play(Pos::high,1.5);verify(2,1,2.5f);
    CHECK(std::abs(w.delivered.p[0]-.132392f)<1e-7f&&std::abs(w.delivered.p[1]+.033872f)<1e-7f);
    w.lead=0;w.actor++;w.model=0x6B13B6B43F959856ull;w.glass=0x7C0F552C;w.scalp=curl;
    w.pair=natural;w.hasDelivered=false;play(Pos::high,1.6);verify(2,0,0);
    CHECK(at68(live.pair.low,natural.low)&&at68(w.delivered,natural.high));
}
void pair75(double hz){
    using mock::other;
    init(750,hz);
    mock::dual=true;other=mock::World{};other.actor=23;other.lead=0;
    other.model=0x6B13B6B43F959856ull;other.scalp=0xCAD7DF59;other.glass=0x7C0F552B;
    other.follow=true;other.pair=baseFor(4);other.pos=Pos::nose;
    w.outfit=0xB54C9127u;w.pair=reference64();
    util::disk[file64()]={{"lucia","7C0F552B"},{"lucia_on","1"},{"lucia_raised","1"},
                          {"jason","30860462"},{"jason_on","1"},{"jason_raised","1"}};
    const auto both=util::disk[file64()];
    auto verifyOther=[](int lead,int grid,bool raised){
        auto& c=companion75.slot;
        CHECK(c.acquired&&c.confirmed&&!c.rig.start67&&c.lead==lead&&c.ped==other.actor&&c.ped!=w.actor);
        CHECK(mock::otherOn&&c.applied68==grid&&high64[lead]==raised&&editor.lead!=lead);
        CHECK(other.hasDelivered&&at68(other.delivered,raised?anchor(grid,defaults(grid)):c.pair.low));
    };
    play(Pos::high,1.5);verify(1,0,0);verifyOther(0,4,true);
    CHECK(at68(other.delivered,baseFor(4).high)&&util::disk[file64()]==both);
    // The game moves the partner back to their nose while both are on scene.
    other.hasDelivered=false;other.pos=Pos::nose;play(Pos::high,.35);
    verifyOther(0,4,true);
    // Toggle just the controlled lead. Only its slot may run a gesture.
    key();play(Pos::nose,2.3);CHECK(!high64[1]&&high64[0]&&live.confirmed);
    verifyOther(0,4,true);
    auto swapLeads=[](){
        const double t=w.time;
        std::swap(w,other);w.time=t;
        w.hasDelivered=other.hasDelivered=false;other.pos=Pos::nose;
    };
    swapLeads();
    play(Pos::high,1.5);verify(2,0,0);verifyOther(1,1,false);
    CHECK(!high64[1]&&high64[0]);
    key();play(Pos::nose,2.3);CHECK(!high64[0]);verifyOther(1,1,false);
    key();play(Pos::high,2.3);verifyOther(1,1,false);
    mock::switching=true;play(Pos::moving,.5);
    CHECK(!mock::otherOn&&!live.acquired&&prefs[0].enabled&&prefs[1].enabled);
    swapLeads();mock::switching=false;
    play(Pos::nose,1.7);CHECK(live.confirmed&&!high64[1]);verifyOther(0,4,true);
    key();play(Pos::high,2.3);CHECK(high64[1]);verifyOther(0,4,true);
    // A missing secondary actor, a borrowed look or a different frame cannot be targeted.
    auto noPartner=[](){
        const auto last=mock::otherCalls;
        play(Pos::high,.85);CHECK(!mock::otherOn&&!companion75.slot.acquired&&mock::otherCalls==last);
        CHECK(live.confirmed&&prefs[0].enabled&&high64[0]&&prefs[1].enabled);
    };
    other.hat=true;noPartner();other.hat=false;play(Pos::high,1.3);verifyOther(0,4,true);
    other.pos=Pos::absent;noPartner();other.pos=Pos::nose;
    // Returning a stale high local pose on a lowered skeleton must not be accepted.
    noPartner();other.hasDelivered=false;
    other.glass++;noPartner();other.glass--;other.look=4;play(Pos::high,1.1);verifyOther(0,4,true);other.look=-1;
    other.outfit=0x11112222;play(Pos::high,.7);verifyOther(0,4,true);other.outfit=0;
    other.twoHair=true;noPartner();other.twoHair=false;
    other.ambiguous=true;noPartner();other.ambiguous=false;
    mock::dual=false;noPartner();mock::dual=true;play(Pos::high,1.65);verifyOther(0,4,true);
    other.actor=w.actor;noPartner();other.actor=25;play(Pos::high,1.65);verifyOther(0,4,true);
    other.scalp=0x1D013211u;other.pair=baseFor(3);
    play(Pos::high,1.4);verifyOther(0,3,true);
    external("lucia_1D013211","1,2.0,-1.0,4.0");
    play(Pos::high,1.5);CHECK(at68(other.delivered,anchor(3,{4,-2,8})));verify(1,0,0);
    // Both counters and settings must survive a late callback or an unloaded character.
    other.deliver=false;other.pos=Pos::nose;other.hasDelivered=false;play(Pos::high,9);
    CHECK(prefs[0].enabled&&high64[0]&&live.confirmed);
    other.deliver=true;play(Pos::high,2.2);CHECK(companion75.slot.confirmed);
    w.deliver=false;w.hasDelivered=false;play(Pos::nose,11);
    CHECK(prefs[1].enabled&&high64[1]&&util::disk[file64()]==both);
    w.deliver=true;play(Pos::high,3.7);verify(1,0,0);
    // Resetting the current actor preserves the other slot.
    reset64();play(Pos::high,1.3);CHECK(!live.acquired&&companion75.slot.confirmed&&mock::otherOn);
    allOff64();play(Pos::high,1);CHECK(!mock::otherOn&&!prefs[0].enabled&&!prefs[1].enabled);
    mock::dual=false;
}
void photo76(double hz){
    using mock::other;
    auto start=[&](int scenario){
        init(scenario,hz);
        mock::dual=true;other=mock::World{};other.actor=23;other.lead=0;
        other.model=0x6B13B6B43F959856ull;other.scalp=0xCAD7DF59;other.glass=0x7C0F552B;
        other.follow=true;other.pair=baseFor(4);other.pos=Pos::nose;
        w.outfit=0xB54C9127u;w.pair=reference64();
        util::disk[file64()]={{"lucia","7C0F552B"},{"lucia_on","1"},{"lucia_raised","1"},
                              {"jason","30860462"},{"jason_on","1"},{"jason_raised","1"}};
        play(Pos::high,1.8);
        CHECK(live.confirmed&&companion75.slot.confirmed&&mock::otherOn);
    };
    auto freeze=[](){w.visible=false;w.playing=false;w.frozen=true;w.stillStep=false;};
    auto resume=[](){w.visible=true;w.playing=true;w.frozen=false;w.stillStep=false;};
    auto stillBoth=[](){
        CHECK(photoHold76&&photoGate76.mask==3&&pending64<0&&live.confirmed&&companion75.slot.confirmed);
        CHECK(!live.rig.start67&&!companion75.slot.rig.start67&&mock::otherOn);
    };
    start(760);
    ui::Menu m;rows(m);m.adjust(5,1.5f);play(Pos::high,1.2);
    const auto ja=w.delivered,lu=other.delivered;
    const auto saved=util::disk;
    const auto saves=w.saves;
    // Photo camera changes, controls go away, both frames reset.
    freeze();w.delivered=w.pair.low;other.delivered=other.pair.low;
    other.pos=Pos::nose;play(Pos::nose,.55);stillBoth();
    CHECK(at68(w.delivered,ja)&&at68(other.delivered,lu));
    key();play(Pos::nose,.75);stillBoth();
    CHECK(util::disk==saved&&saves==w.saves);
    // The renderer can hold a still for far longer than the normal watchdog.
    w.deliver=other.deliver=false;play(Pos::nose,35);stillBoth();
    w.deliver=other.deliver=true;w.delivered=w.pair.low;
    other.delivered=other.pair.low;play(Pos::nose,.3);stillBoth();
    CHECK(at68(w.delivered,ja)&&at68(other.delivered,lu));
    resume();play(Pos::high,1);verify(1,1.5f,0);CHECK(!photoHold76&&util::disk==saved);
    // Normal commands still work. A lowered choice must remain lowered in the photo.
    key();play(Pos::nose,2.3);CHECK(!high64[1]&&high64[0]);
    const auto before=util::disk;const auto low=w.delivered;
    freeze();w.stillStep=true;w.frozen=false;w.delivered=ja;play(Pos::high,.9);stillBoth();
    CHECK(at68(w.delivered,low)&&at68(other.delivered,lu)&&before==util::disk);
    resume();play(Pos::nose,1);CHECK(!photoHold76&&live.confirmed);
    // Resume after a complete script stall with a matching clock sample.
    w.frozen=true;w.visible=true;w.playing=true;w.deliver=other.deliver=false;
    w.time+=120;play(Pos::nose,1.3);stillBoth();
    resume();w.deliver=other.deliver=true;play(Pos::nose,1);CHECK(!photoHold76&&live.confirmed);
    // A normal moving script camera never gets the photo exception.
    w.visible=false;play(Pos::nose,.7);
    CHECK(!photoHold76&&live.confirmed&&mock::otherOn&&util::disk==before);
    CHECK(!w.story&&!other.story&&at68(w.delivered,low)&&at68(other.delivered,lu));
    // R7.8 story cameras may keep the stored direction, never a gesture.
    start(761);freeze();w.cut=true;play(Pos::high,.5);
    CHECK(scene78&&!photoHold76&&live.confirmed&&mock::otherOn&&companion75.slot.confirmed);
    CHECK(w.story&&other.story&&w.hold&&other.hold);
    // A moving camera, no input and both mounts reset in the same frame.
    start(7801);m.adjust(5,1.5f);play(Pos::high,1.2);
    const auto profile=util::disk;
    const auto upJason=w.delivered,upLucia=other.delivered;
    w.visible=false;w.cinema=true;w.playing=false;w.cut=true;
    w.delivered=w.pair.low;other.delivered=other.pair.low;other.pos=Pos::nose;
    play(Pos::high,.35);key();m.adjust(5,3.0f);play(Pos::high,2.3);
    CHECK(scene78&&!photoHold76&&live.confirmed&&companion75.slot.confirmed&&mock::otherOn);
    CHECK(w.story&&other.story&&w.hold&&other.hold&&pending64<0);
    CHECK(at68(w.delivered,upJason)&&at68(other.delivered,upLucia)&&profile==util::disk);
    // A fade or switch removes the old grants. Resume with a new wardrobe
    // context only on the same identified leads and same pair.
    w.faded=true;play(Pos::high,.5);CHECK(!live.acquired&&!mock::otherOn);
    w.faded=false;mock::switching=true;play(Pos::high,.45);CHECK(!live.acquired&&!mock::otherOn);
    mock::switching=false;w.look=42;other.look=24;w.outfit=other.outfit=0x18C0BEEFu;
    w.hasDelivered=other.hasDelivered=false;play(Pos::nose,.5);play(Pos::high,1.6);
    CHECK(live.confirmed&&companion75.slot.confirmed&&mock::otherOn&&w.story&&other.story);
    CHECK(at68(w.delivered,upJason)&&at68(other.delivered,upLucia)&&profile==util::disk);
    w.cut=false;w.cinema=false;resume();play(Pos::high,.8);
    CHECK(!scene78&&!photoHold76&&live.confirmed&&companion75.slot.confirmed&&mock::otherOn&&profile==util::disk);
    w.look=other.look=-1;w.outfit=0xB54C9127;other.outfit=0;play(Pos::high,2);
    CHECK(live.confirmed&&companion75.slot.confirmed&&!w.story&&!other.story&&profile==util::disk);
    // Partner wears a temporary story outfit, then the photo camera takes over.
    start(7806);freeze();w.cut=true;other.look=26;play(Pos::high,1.5);
    CHECK(mock::otherOn&&companion75.slot.confirmed&&live.confirmed);
    w.cut=false;play(Pos::high,.75);
    CHECK(!scene78&&photoHold76&&photoGate76.mask==3&&mock::otherOn&&live.confirmed);
    // The persistent actor index can briefly point both slots at the same ped.
    start(7807);freeze();w.cut=true;other.actor=w.actor;play(Pos::high,.5);
    CHECK(!live.acquired&&!mock::otherOn);
    other.actor=23;play(Pos::high,1.5);CHECK(live.confirmed&&companion75.slot.confirmed);
    // Either participant may remove/change their pair or cover their face.
    start(7802);freeze();w.cut=true;play(Pos::high,.55);
    play(Pos::absent,.5);CHECK(!live.acquired&&mock::otherOn);
    other.hat=true;play(Pos::high,1.4);CHECK(live.confirmed&&!mock::otherOn);
    other.hat=false;w.hat=true;play(Pos::high,1.3);CHECK(!live.acquired&&mock::otherOn);
    w.hat=false;other.glass++;play(Pos::high,1.3);CHECK(live.confirmed&&!mock::otherOn);
    w.glass++;other.glass--;play(Pos::high,1.3);CHECK(!live.acquired&&mock::otherOn);
    w.glass--;w.badId=true;play(Pos::high,.55);CHECK(!live.acquired&&!mock::otherOn);
    w.badId=false;other.badId=true;play(Pos::high,1.3);CHECK(live.confirmed&&!mock::otherOn);
    other.badId=false;play(Pos::high,1.4);CHECK(live.confirmed&&companion75.slot.confirmed);
    // Scene interrupts an operation. No pending choice may be committed.
    start(7803);const auto previous=util::disk;key();CHECK(pending64==1);
    freeze();w.cut=true;play(Pos::high,1.8);
    CHECK(scene78&&pending64<0&&!live.rig.start67&&live.confirmed&&high64[1]&&util::disk==previous);
    allOff64();play(Pos::high,1.6);CHECK(!live.acquired&&!mock::otherOn);
    // Independent directions and a change of controlled protagonist.
    start(7804);key();play(Pos::nose,2.3);CHECK(!high64[1]&&high64[0]);
    const auto choice=util::disk;const auto lowered=w.delivered;
    freeze();w.cut=true;w.delivered=w.pair.high;other.delivered=other.pair.low;
    play(Pos::nose,2.4);
    CHECK(!live.verifiedRaised&&companion75.slot.verifiedRaised&&live.confirmed&&companion75.slot.confirmed);
    CHECK(at68(w.delivered,lowered)&&at68(other.delivered,upLucia)&&choice==util::disk);
    const double elapsed=w.time;std::swap(w,other);w.time=elapsed;
    freeze();w.cut=true;w.delivered=w.pair.low;other.delivered=other.pair.high;
    // Initially geometry and mount contradict each other. Wait for stable
    // input rather than adopting either ambiguous endpoint.
    play(Pos::high,.45);CHECK(!live.acquired&&!mock::otherOn);
    other.pos=Pos::high;play(Pos::nose,.35);play(Pos::high,2.2);
    CHECK(live.lead==0&&live.confirmed&&companion75.slot.lead==1&&companion75.slot.confirmed);
    CHECK(at68(other.delivered,lowered)&&at68(w.delivered,upLucia)&&choice==util::disk);
    w.cut=false;play(Pos::high,1);stillBoth();CHECK(!scene78&&!w.story&&!other.story);
    w.cut=true;play(Pos::high,.55);CHECK(!photoHold76&&scene78&&w.story&&other.story);
    w.cut=false;resume();play(Pos::high,1.5);CHECK(live.confirmed&&mock::otherOn&&!scene78&&!photoHold76);
    // No expired pause grants across loss of confirmation or native query.
    start(7805);freeze();w.cut=true;play(Pos::high,.7);
    w.deliver=other.deliver=false;play(Pos::high,7);
    CHECK(!live.confirmed&&!companion75.slot.confirmed&&!w.hold&&!other.hold);
    w.deliver=other.deliver=true;play(Pos::high,2.4);
    CHECK(live.confirmed&&companion75.slot.confirmed&&w.hold&&other.hold);
    w.sdk=false;play(Pos::high,.45);CHECK(!scene78&&!live.acquired&&!mock::otherOn);
    std::printf("R7.8 story camera and dual mount checks passed at %.0f Hz\n",hz);
    start(762);freeze();w.cinema=true;play(Pos::high,.5);
    stillBoth();CHECK(!w.story&&!other.story);
    start(763);freeze();play(Pos::high,.4);stillBoth();w.faded=true;play(Pos::nose,.4);
    CHECK(!live.acquired&&!mock::otherOn);
    start(764);freeze();play(Pos::high,.4);mock::switching=true;play(Pos::nose,.4);
    CHECK(!live.acquired&&!mock::otherOn);
    // Keep each subject independent. A rebuilt rig is eligible only for the same player and selected pair.
    for(int n=0;n<9;++n){
        start(770+n);freeze();play(Pos::high,.5);stillBoth();
        const auto file=util::disk;
        switch(n){
            case 0:w.hat=true;break;
            case 1:w.glass++;break;
            case 2:w.scalp++;break;
            case 3:w.model++;break;
            case 4:w.look++;break;
            case 5:w.ambiguous=true;break;
            case 6:w.outfit++;break;
            case 7:w.actor++;break;
            case 8:w.enable=false;break;
        }
        play(Pos::high,.75);
        CHECK(live.acquired==(n==2||n==4||n==6)&&mock::otherOn&&util::disk==file);
        w.hat=false;w.enable=true;play(Pos::high,.85);
        CHECK(live.acquired==(n==0||n==2||n==4||n==6||n==8));
        CHECK(mock::otherOn&&util::disk==file);
    }
    start(780);freeze();play(Pos::high,.6);stillBoth();
    other.hat=true;play(Pos::high,.7);CHECK(live.acquired&&!mock::otherOn);
    other.hat=false;play(Pos::high,.8);stillBoth();
    resume();play(Pos::high,2);CHECK(mock::otherOn&&companion75.slot.confirmed);
    const double t=w.time;std::swap(w,other);w.time=t;
    w.hasDelivered=other.hasDelivered=false;play(Pos::high,2);
    CHECK(live.lead==0&&live.confirmed&&companion75.slot.confirmed);
    freeze();play(Pos::high,2);stillBoth();
    allOff64();play(Pos::high,.4);CHECK(!live.acquired&&!mock::otherOn&&!prefs[0].enabled&&!prefs[1].enabled);
    start(781);key();CHECK(pending64>=0);
    freeze();play(Pos::high,.7);CHECK(live.confirmed&&!live.rig.start67&&pending64<0&&high64[1]);
    CHECK(photoHold76&&at68(w.delivered,live.verifiedAim.high));
    start(782);freeze();w.sdk=false;play(Pos::high,.4);CHECK(!live.acquired&&!mock::otherOn);
    // Loss of control can precede the camera transition by one sample.
    // R7.10: non-story cameras, disabled player control and body animations.
    // The game may reset both mounts in either direction at any transition.
    start(7100);
    key();play(Pos::nose,2.4);CHECK(!high64[1]&&high64[0]);
    const auto lockFile=util::disk;
    const auto onNose=w.delivered,onHead=other.delivered;
    auto movingBoth=[&](unsigned mode){
        w.delivered=w.pair.high;other.delivered=other.pair.low;
        other.pos=Pos::nose;play(Pos::nose,.6);
        CHECK(motion710.mode==mode&&!scene78&&!photoHold76);
        CHECK(live.confirmed&&companion75.slot.confirmed&&mock::otherOn);
        CHECK(!w.story&&!other.story&&!live.rig.start67&&pending64<0);
        CHECK(at68(w.delivered,onNose)&&at68(other.delivered,onHead)&&util::disk==lockFile);
    };
    w.cinema=true;movingBoth(1);key();movingBoth(1);
    w.visible=false;movingBoth(1);
    w.cinema=false;movingBoth(2);
    w.visible=true;w.playing=false;movingBoth(3);
    w.playing=true;w.ragdoll710=true;movingBoth(4);key();movingBoth(4);
    w.ragdoll710=false;w.swim710=true;movingBoth(4);
    w.swim710=false;w.dive710=true;movingBoth(4);
    w.dive710=false;w.visible=false;w.cinema=true;
    for(int pass=0;pass<5;++pass){
        movingBoth(1);resume();w.cinema=false;play(Pos::nose,.45);
        CHECK(live.confirmed&&mock::otherOn&&!motion710.mode);
        w.visible=false;w.cinema=true;
    }
    freeze();play(Pos::nose,.6);stillBoth();resume();movingBoth(1);
    w.cut=true;play(Pos::nose,.7);CHECK(scene78&&w.story&&other.story);
    w.cut=false;movingBoth(1);
    w.faded=true;play(Pos::nose,.4);CHECK(!live.acquired&&!mock::otherOn);
    w.faded=false;play(Pos::nose,1.5);movingBoth(1);
    mock::switching=true;play(Pos::nose,.55);CHECK(!live.acquired&&!mock::otherOn);
    mock::switching=false;play(Pos::nose,1.45);movingBoth(1);
    w.hat=true;play(Pos::nose,.6);CHECK(!live.acquired&&mock::otherOn);
    w.hat=false;play(Pos::nose,1.6);movingBoth(1);
    other.glass++;play(Pos::nose,.5);CHECK(live.acquired&&!mock::otherOn);
    other.glass--;play(Pos::nose,1.5);movingBoth(1);
    play(Pos::absent,.5);CHECK(!live.acquired&&mock::otherOn);
    play(Pos::nose,1.4);movingBoth(1);
    w.badId=true;play(Pos::nose,.5);CHECK(!live.acquired&&!mock::otherOn);
    CHECK(util::disk==lockFile);
    // Actual black Square Shades on the player. Interrupt a manual toggle,
    // retain the SAVED raised choice, then re-acquire during a camera.
    init(7101,hz);w.glass=0x3E2AB6EFu;w.rawCat79=0xAA762282u;w.scalp=0xB54C9127u;
    raiseNow();const auto high=w.delivered;const auto profile710=util::disk;
    key();CHECK(pending64==1);w.visible=false;w.cinema=true;w.playing=false;
    w.hasDelivered=false;play(Pos::nose,.24);play(Pos::high,1.1);
    CHECK(live.confirmed&&pending64<0&&!live.rig.start67&&at68(w.delivered,high)&&!w.story);
    w.glass++;play(Pos::high,.5);CHECK(!live.acquired);
    w.glass--;w.hasDelivered=false;play(Pos::nose,.24);play(Pos::high,1.1);
    CHECK(live.confirmed&&at68(w.delivered,high)&&util::disk==profile710);
    std::printf("PASS R7.10 motion lock and camera transitions at %.0f Hz\n",hz);
    // Same pair during look churn, swapping to a separate wardrobe item,
    // returning to the selected pair, companion-only activity, and a direct
    // transition out of a cinematic. No input, new gestures or profile writes.
    start(7110);
    const auto before711=util::disk;const auto selected711=w.delivered;
    for(int n=0;n<24;++n){
        w.outfit=0xCAFE0000u+n;w.look=10+n;
        other.look=100+n;other.outfit=0xFEED0000u+n;
        other.ragdoll710=(n%3==1);other.swim710=(n%3==2);
        w.cinema=n>=6&&n<13;w.cut=n>=12&&n<17;w.visible=n<3||n>=15;
        w.playing=n<8||n>=16;
        w.delivered=w.pair.low;other.delivered=other.pair.low;
        play(Pos::high,.26);
        CHECK(live.confirmed&&companion75.slot.confirmed&&mock::otherOn);
        CHECK(!live.rig.start67&&at68(w.delivered,selected711)&&util::disk==before711);
    }
    w.glass=0x3E2AB6EFu;w.rawCat79=0xAA762282u;w.cut=true;
    play(Pos::nose,.65);CHECK(!live.acquired&&mock::otherOn&&util::disk==before711);
    w.glass=0x30860462u;w.rawCat79=0xD49A5421u;w.hasDelivered=false;
    play(Pos::nose,.18);play(Pos::high,1.05);
    CHECK(live.confirmed&&live.item==0x30860462u&&at68(w.delivered,selected711));
    w.cut=false;freeze();play(Pos::high,.7);stillBoth();
    w.glass=0x3E2AB6EFu;w.rawCat79=0xAA762282u;
    play(Pos::high,.5);CHECK(!live.acquired&&mock::otherOn);
    w.glass=0x30860462u;w.rawCat79=0xD49A5421u;play(Pos::high,1.1);stillBoth();
    CHECK(util::disk==before711);
    // An animation reset cannot invert the meaning of the next manual key.
    resume();play(Pos::high,.9);w.pos=Pos::nose;w.delivered=w.pair.low;
    key();CHECK(pending64==1&&want64==0&&!live.rig.start67);
    play(Pos::nose,1.1);CHECK(!high64[1]&&live.confirmed&&high64[0]);
    std::printf("PASS R7.11 selected pair only, wardrobe changes, cut to photo, return and toggle at %.0f Hz\n",hz);
    start(783);w.frozen=true;w.playing=false;play(Pos::high,.55);stillBoth();
    w.visible=false;play(Pos::high,.55);stillBoth();
    // When all script updates stop and the game clock advances on resume,
    // the first callback may be missing. Keep verification separate from writes.
    resume();play(Pos::high,2.5);
    const auto original=util::disk;
    w.deliver=other.deliver=false;w.time+=120;play(Pos::high,.16);
    CHECK(!photoHold76&&live.confirmed&&companion75.slot.confirmed);
    w.deliver=other.deliver=true;play(Pos::high,1.35);
    CHECK(live.confirmed&&companion75.slot.confirmed&&util::disk==original);
    // One confirmed actor alone is enough. Never create an absent partner.
    start(784);mock::dual=false;play(Pos::high,.55);
    CHECK(!mock::otherOn&&live.confirmed);
    freeze();play(Pos::high,10);CHECK(photoHold76&&photoGate76.mask==1&&!mock::otherOn);
    resume();play(Pos::high,1.5);CHECK(!photoHold76&&live.confirmed);
    mock::dual=false;
}

void allStyles(){
    int i=0;
    for(auto style:styles){
        init(++i,60);
        w.lead=style.lead;w.scalp=style.id;w.outfit=w.scalp;
        CHECK(hair65::catalog69(w.lead,w.scalp)==style.profile);
        raiseNow();
        int p=style.profile;
        auto d=defaults(mountFor(w.lead,p));
        verify(p,.5f*d.up,.5f*d.front);
        ui::Menu m;rows(m);m.adjust(5,-.5f);play(Pos::high,.6);verify(p,-.5f,.5f*d.front);
        resetPlugin();play(Pos::high,1.3);verify(p,-.5f,.5f*d.front);
        m.items[4].fn();play(Pos::high,.6);verify(p,.5f*d.up,.5f*d.front);
        CHECK(settings.data.kv.size()==1);
    }
    CHECK(i==232);
}
}
int main(){
    harness::startupAndFit();
    harness::catalogTests79();
    for(double hz:{24.,30.,60.,120.,165.})harness::release718(hz);
    puts("PASS native handoff, restore selected pair, no double gesture or gesture in combat.");
    for(double hz:{24.,30.,60.,120.,165.})harness::userTests(hz);
    for(double hz:{24.,30.,60.,120.,165.})harness::lucia74(hz);
    puts("PASS Lucia real endpoints, independent actor presets, raised reload, resets, opposite bounds, switch, different frame, same hairstyle. Mock game.");
    for(unsigned mask=0;mask<4;++mask){
        CHECK(lensSlots::owner(mask,10,10,20)==((mask&1)?0:-1));
        CHECK(lensSlots::owner(mask,20,10,20)==((mask&2)?1:-1));
        CHECK(lensSlots::owner(mask,30,10,20)<0);
        CHECK(lensSlots::owner(mask,0,0,0)<0);
    }
    CHECK(lensSlots::owner(3,10,10,10)<0);
    for(double hz:{24.,30.,60.,120.,165.})harness::pair75(hz);
    puts("PASS 2 persistent leads, 5 rates, owner routing, both directions, independent positions, re-entry, wrong actor, missing pair, late callbacks, hat, hair change, reset, no partner gestures.");
    for(double hz:{24.,30.,60.,120.,165.})harness::photo76(hz);
    puts("PASS photo hold, both leads and directions, paused timer, zero timestep, silent frames, transitions and guard cases at 5 rates (simulated).");
    harness::angles();
    harness::extremes();
    harness::allStyles();
    puts("PASS 232 catalog entries, 5 frame rates. F4 callbacks, two defaults, local save/reload, same and cross-class hair, new frames, actor isolation, reset, external edits, bad data, guards and failure paths (mock SDK).");
}
