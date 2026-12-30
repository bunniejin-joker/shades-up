// Toggle only the verified eyewear mount. Never clear an outfit or wear a different piece.
namespace shadesUp {
using Key=metaped::PieceKey;
struct Lens {
    uint32_t cat=0, item=0;
    Key key{};
    uint64_t def=0;
};
struct View {
    int lead=-1;
    Ped p{};
    uint64_t model=0;
    bool hat=false, ready=false;
    std::vector<Lens> eyes;
    shadePose::LookContext64 context{};
    hair65::Gear gear;
};
bool lens(uint32_t c) {
    return c==0xD49A5421u||c==0xBE054C73u||c==0x1C1DD8CEu||
           c==0x7A4CDFC3u||c==0xBD36AE49u||c==0x3599A872u;
}
// The worn part type is authoritative. Shops, rewards and wardrobe extras
// can all share the same mount. Collapse proxy and style components by item.
bool primary64(std::vector<Lens>& eyes){
    Lens chosen{};int best=0;bool ambiguous=false;
    for(const auto& x:eyes){
        if(!x.item||!lens(x.cat))continue;
        int rank=(x.cat==0xD49A5421u||x.cat==0x7A4CDFC3u)?3:
            (x.cat==0xBE054C73u||x.cat==0xBD36AE49u)?2:1;
        if(rank>best){best=rank;chosen=x;ambiguous=false;}
        else if(rank==best&&x.item!=chosen.item)ambiguous=true;
    }
    if(!best||ambiguous){eyes.clear();return false;}
    eyes.assign(1,chosen);return true;
}
bool cover(uint32_t c) {
    switch(c){
    case 0x9925C067u:case 0x1D79B81Cu:case 0xF9C3EB12u:case 0x119F1244u:
    case 0xFC12C26Eu:case 0x6AA98185u:case 0x7505EF42u:case 0xAD29236Eu:case 0xD06BD5B2u:return true;
    default:return false;
    }
}
bool equal(const Lens& x,const Lens& y){
    return x.item==y.item&&x.cat==y.cat&&x.key.lo==y.key.lo&&x.key.hi==y.key.hi;
}
bool contains(const View& v,const Lens& x) {
    for(const Lens& y:v.eyes)if(equal(x,y))return true;
    return false;
}
// Resolve only items on the live ped. A previous preference or a purchase
// is never evidence that a pair is mounted. Index the bundled catalog once.
bool eyewear79(uint32_t id){
    if(!id)return false;
    static const auto ids=[]{
        std::vector<uint32_t> yes,no;
        auto glasses=[](int i){
            return i>=0 && size_t(i)<sizeof(kCats)/sizeof(*kCats)
                && std::string(kCats[i].name)=="Glasses";
        };
        for(const auto& c:kItems)
            (glasses(c.cat)&&glasses(c.parts)?yes:no).push_back(c.id);
        for(const auto& c:kExtras)
            (c.kind==kExtraKit&&glasses(c.cat)?yes:no).push_back(c.item);
        // Refuse conflicting categories even if a later catalog adds aliases.
        std::sort(no.begin(),no.end());
        yes.erase(std::remove_if(yes.begin(),yes.end(),[&](uint32_t x){
            return std::binary_search(no.begin(),no.end(),x);
        }),yes.end());
        std::sort(yes.begin(),yes.end());
        return yes;
    }();
    return std::binary_search(ids.begin(),ids.end(),id);
}

void resolve79(View& v,const std::vector<metaped::Worn>& list){
    bool native=false;
    for(const auto& w:list) {
        v.gear.add(w.cat,w.item,w.keyAt>=0,w.keyAt>=0?w.key.lo:0,w.keyAt>=0?w.key.hi:0);
        if(cover(w.cat)){v.hat=true;continue;}
        if(!lens(w.cat))continue;
        native|=w.item!=0;
        Lens x{w.cat,w.item,w.keyAt>=0?w.key:Key{},w.def};
        if(!contains(v,x))v.eyes.push_back(x);
    }
    if(native||v.hat)return;
    for(const auto& w:list){
        if(hair65::group(w.cat)!=hair65::Unknown||!eyewear79(w.item))continue;
        if(w.keyAt>=0&&uint32_t(w.key.lo)!=w.item)continue;
        // Normalize for local comparison only. No category or inventory write.
        constexpr uint32_t main=0xD49A5421u;
        Lens x{main,w.item,w.keyAt>=0?w.key:Key{},w.def};
        if(!contains(v,x))v.eyes.push_back(x);
        v.gear.add(main,w.item,w.keyAt>=0,x.key.lo,x.key.hi);
    }
}

bool photoHold76=false;
bool scene78=false;
bool playingScene78(){
    // Native profile 1.0.2.1 lists ANIMSCENE::_IS_CUTSCENE_PLAYING.
    // The SDK exposes that same no-arg query as an unnamed AUDIO wrapper.
    return game::nativeOk(0x5729033625EDA6F2ull)&&AUDIO::_0x5729033625EDA6F2();
}
bool sceneRig78(const shadePose::Rig64& r,int i){
    if(!r.matched||r.start67)return false;
    return i==1?(r.head==218&&r.root==290&&r.parent==289&&r.base==560):
           i==0&&(r.head==220&&r.root==302&&r.parent==301&&r.base==596);
}
bool loaded=false;
double lastUser=-10;
const char* tr(const char* zh,const char* en){return i18n::language()=="zh-CN"?zh:en;}
int who(){
    const int i=game::lead();return (i==1||i==0)?i:-1;
}
// Read only. An outfit id can also be the game's temporary wardrobe override.
// Never clear it or reconstruct a look to move the frame.
Ped persistent75(int actor){
    return PERSCHAR::_GET_PERSCHAR_PED_INDEX(PERSCHAR::VI_GET_PERSISTENT_CHARACTER(actor?kJason:kLucia));
}
bool partnerIdentity75(const Ped& p,int actor){
    if(actor<0||actor>1||who()!=1-actor||STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS())return false;
    const Ped controlled=game::me();
    return p!=controlled&&alive(controlled)&&game::basePed()==controlled&&!game::transformed()&&
        persistent75(1-actor)==controlled&&persistent75(actor)==p&&alive(p)&&
        bool(PED::IS_PED_MALE(p))==bool(actor)&&bool(PED::IS_PED_MALE(controlled))!=bool(actor);
}
bool read(View& v,bool manual,int partner=-1,bool stillRecheck=false) {
    auto stop=[&](const char* code,const char* zh,const char* en,const char* why=""){
        if(manual){
            util::log("Shades Up: blocked=%s actor=%d outfit=%08X look=%d detail=%s",
                code,v.lead,v.context.outfit,v.context.look,why?why:"");
            util::notify("%s",tr(zh,en));
        }
        return false;
    };
    if(photoHold76&&!stillRecheck)return stop("photo","拍照中保持原位，请退出拍照后再调整","Exit photo mode before adjusting glasses.");
    if(jobs::busy())return stop("job","修改器还在处理操作，完成后再按 5","Wait for the current job to finish.",jobs::current());
    if(STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS())return stop("switch","正在切换主角","Switching protagonists.");
    if(CAM::IS_SCREEN_FADED_OUT())return stop("fade","正在过场或载入","Screen faded out.");
    v.lead=partner<0?who():partner;if(v.lead<0)return stop("lead","未识别到杰森或露西娅","Jason or Lucia required.");
    if(partner>=0){
        const auto other=persistent75(partner);
        if(!partnerIdentity75(other,partner))return false;
        v.p=other;
    }else v.p=game::me();
    if(!alive(v.p))return stop("actor","当前主角暂时不可用","Actor unavailable.");
    if((partner<0&&game::basePed()!=v.p)||game::transformed())return stop("model","请先恢复主角原模型","Restore the original character model first.");
    if(g_keep)return stop("keep","请先关闭强制脱衣","Turn off Stay Undressed.");
    if(wearlook::active()||wearlook::anyOn())return stop("wearlook","请先退出借用他人外观模式","Disable Wear Their Look.");
    if(!stillRecheck&&PED::IS_PED_RAGDOLL(v.p))return stop("ragdoll","等主角站稳再按 5","Wait for the actor to recover.");
    if(!stillRecheck&&(PED::IS_PED_SWIMMING(v.p)||PED::IS_PED_DIVING(v.p)))return stop("water","游泳或潜水时暂停推眼镜","Unavailable while swimming or diving.");
    const auto h=v.lead?kJason:kLucia;
    if(PERSCHAR::_GET_PERSCHAR_PED_INDEX(PERSCHAR::VI_GET_PERSISTENT_CHARACTER(h))!=v.p)
        return stop("identity","主角身份已变化，请重新按 5","Player changed.");
    v.model=game::modelOf(v.p);
    if(!v.model)return stop("no-model","主角模型尚未就绪","Player model not ready.");
    v.context={uint32_t(vh::invoke<int>(kGetOutfit,h)),lastLook(v.p)};
    if(!stillRecheck&&!CAM::IS_GAMEPLAY_CAM_RENDERING())return stop("camera","请先返回游戏镜头","Return to the gameplay camera.");
    if(!stillRecheck&&v.context.custom()&&!PLAYER::IS_PLAYER_PLAYING(game::player()))
        return stop("script","当前主角暂时无法操作","Player control unavailable.");
    std::vector<metaped::Worn> list;
    std::string why;
    if(!metaped::canWear(&why))return stop("loader","衣柜组件不可用，详情已记录","Wardrobe components unavailable.",why.c_str());
    if(!metaped::worn(v.p,&list,&why))return stop("worn","暂时读不到身上配件，详情已记录","Could not read accessories.",why.c_str());
    if(list.empty())return stop("empty","当前造型还在加载","Appearance not loaded yet.");
    resolve79(v,list);
    v.gear.finish();
    if(v.gear.ambiguous)return stop("scalp","发型正在切换，稍等一会儿","Hair change in progress.");
    const auto candidates=v.eyes.size();
    const bool ok=primary64(v.eyes);
    if(manual)util::log("Shades Up: read actor=%d outfit=%08X look=%d parts=%zu hairPart=%08X eyes=%zu item=%08X hat=%d",
         v.lead,v.context.outfit,v.context.look,list.size(),v.gear.scalp,candidates,ok?v.eyes[0].item:0u,int(v.hat));
    if(manual&&ok)for(const auto& w:list)if(w.item==v.eyes[0].item){
        util::log("Shades Up: active item=%08X rawCat=%08X source=%s",w.item,w.cat,lens(w.cat)?"slot":"catalog");
    }
    if(!manual&&(v.hat||!ok))shadePose::forget29(v.lead);
    if(v.hat)return stop("cover","请先摘下帽子或面具","Remove headgear first.");
    if(!ok){
        if(candidates)return stop("ambiguous","无法确认唯一的眼镜，请重新佩戴","Eyewear ambiguous. Re-equip the pair.");
        return stop("no-glasses","当前造型没有检测到眼镜","No eyewear detected.");
    }
    v.ready=true;
    return true;
}

shadePose::Setting64 prefs[2];
bool high64[2]={true,true};
int want64=-1;
struct Live64 {
    int lead=-1;
    uint32_t item=0;
    Ped ped{};
    uint64_t model=0;
    shadePose::LookContext64 context{};
    hair65::Gear gear;
    shadePose::Rig64 rig;
    shadePose::Pair63 pair;
    double since=0,report=0;
    unsigned long calls=0;
    bool acquired=false,confirmed=false,exact=false;
    shadePose::Pair63 verifiedAim{};
    bool verifiedRaised=false;
    shadePose::Point origin68{};
    int applied68=-1;
    shadePose::Point shown{};
};
Live64 live;
double next64=0,waitUntil64=0;
int pending64=-1;
util::Ini noseCache;
#include "reach67_ui.inc"
#include "glasses_fit.inc"
std::wstring file64(){return util::dataDir()+L"shades_up_state.ini";}
void store64(){
    bodyshape::hintSelectedPair(0.,false);
    util::Ini ini;
    for(int i:{0,1}){
        std::string k=i?"jason":"lucia";
        ini.set(k,util::fmt("%08X",prefs[i].item));ini.seti(k+"_on",int(prefs[i].enabled));
        ini.seti(k+"_raised",int(high64[i]));
    }
    ini.saveSoon(file64(),"# One selected pair per protagonist. Only native-compatible eyewear.\n");
}
void drop64();
void start64(){
    if(loaded)return;
    loaded=true;
    noseCache.load(util::dataDir()+L"shades_up_native_fit.ini");
    settings.reload(util::now());
    util::Ini ini;
    bool hint=false;
    if(ini.load(file64())){
        for(int i:{0,1}){
            std::string k=i?"jason":"lucia";auto value=ini.get(k);
            high64[i]=ini.geti(k+"_raised",1)==1;
            unsigned item=0;
            if(value.size()==8&&sscanf(value.c_str(),"%8X",&item)==1&&item!=0)
                prefs[i]={item,ini.geti(k+"_on",0)==1};
            if (prefs[i].enabled && high64[i] && item && value.size()==8 &&
                value.find_first_not_of("0123456789abcdefABCDEF")==std::string::npos) hint=true;
        }
    }
    bodyshape::hintSelectedPair(util::now(),hint);
    util::log("Shades Up 0.1.0-beta.5 ready: continuous selected pair, wardrobe fallback, scene lock, per-hair fit, Num5. Jason=%08X/%d Lucia=%08X/%d",
        prefs[1].item,int(prefs[1].enabled),prefs[0].item,int(prefs[0].enabled));
}
void drop64(){
    finish67(live,"cancelled");
    shadePose::release();live={};editor={};
}
void releaseBoth75();
void allOff64(){
    start64();releaseBoth75();pending64=-1;
    shadePose::forget29(0);shadePose::forget29(1);
    prefs[0].enabled=prefs[1].enabled=false;store64();
}
void reset64(){
    int i=who();if(i<0)return;
    start64();drop64();shadePose::forget29(i);pending64=-1;prefs[i]={};store64();
    util::notify(tr("本角色已恢复自动推镜，保留发型微调","Automatic movement restored. Hair adjustments kept."));
}
bool acquire64(const View& v,Live64& l,double now,bool inspect,bool partner=false){
    shadePose::Frame f;
    if(!(partner?shadePose::observePartner(v.p,f):shadePose::observe(f)))return false;
    const auto rig=shadePose::match64(f);
    const auto ref=shadePose::baseFor(shadePose::mountFor(v.lead,hair65::automatic(v.lead,v.gear.scalp)));
    const bool ok=f.mounted&&shadePose::plan64(rig,f.mount,l.pair,ref);
    if(ok){
        l.origin68=f.mount;
        // Never derive the nose from the height of a hairstyle. Use a previously
        // verified lower pose for this frame when available, otherwise stock.
        // A previous release could leave the Jason fallback on Lucia during
        // reload. Do not learn that particular position as her resting pose.
        if(rig.raised||(v.lead==0&&shadePose::at68(f.mount,shadePose::reference64().low)))l.pair=ref;
        const auto token=hair65::noseKey(v.lead,v.model,v.eyes.front().item,v.gear,rig);
        shadePose::Point seen;
        if(!token.empty()&&hair65::decode(noseCache.get(token),seen)&&hair65::usablePair({seen,ref.high},ref)&&
            (rig.raised||shadePose::sameLocal(seen,f.mount))){
            l.pair.low=seen;l.exact=true;
        }
        if(!partner&&rig.raised&&live.acquired&&live.confirmed&&live.ped==v.p&&live.lead==v.lead&&
           live.model==v.model&&live.item==v.eyes.front().item&&live.gear.same(v.gear)&&
           live.context.sameAs(v.context)&&hair65::sameRig(rig,live.rig)&&
           live.applied68>0&&shadePose::at68(f.mount,live.shown)){
            l.pair=live.pair;l.exact=live.exact;
        }
    }
    if(!ok&&inspect&&now>waitUntil64){
        util::log("Shades Up incompatible mount item=%08X root=%d",v.eyes[0].item,rig.root);
    }
    if(!ok)return false;
    l.gear=v.gear;l.context=v.context;l.lead=v.lead;l.item=v.eyes.front().item;l.model=v.model;l.ped=v.p;l.rig=rig;
    l.since=now;l.report=now+.24;l.calls=partner?shadePose::partnerCalls():shadePose::calls();l.acquired=true;
    return true;
}
#include "glasses_partner.inc"
void releaseBoth75(){
    companion75.reset();drop64();
}
void key(){
    if(scene78||playingScene78()||CAM::IS_CINEMATIC_CAM_RENDERING()||!PLAYER::IS_PLAYER_PLAYING(game::player()))return;
    start64();const double now=util::now();
    if(companion75.slot.acquired&&companion75.slot.lead==who())companion75.reset();
    if(now-lastUser<.26||live.rig.start67)return;
    lastUser=now;
    if(pending64>=0&&pending64==who()){pending64=-1;drop64();return util::notify(tr("已取消本次锁定","Cancelled."));}
    View v;
    if(!read(v,true))return;
    const int i=v.lead;
    const auto id=v.eyes[0].item;
    if(originalPlaying718(v.p)){
        nativeActor718=v.p;drop64();next64=now+.08;return;
    }
    nativeActor718={};
    // Sample before release. If a game animation is between the two endpoints,
    // wait for a stable pose and commit only after the requested side is read back.
    Live64 current;
    bool stable=acquire64(v,current,now,true);
    // Use the saved endpoint when an animation momentarily forced the
    // other pose. A new pair still toggles from its own measured pose.
    want64=prefs[i].selected(id)?int(!high64[i]):stable?int(!current.rig.raised):-1;
    shadePose::forget29(i);drop64();
    if(stable){
        live=current;
        if(want64!=int(live.rig.raised))request67(v,live,now);
    }
    else {live.gear=v.gear;live.context=v.context;live.lead=i;live.item=id;live.ped=v.p;live.model=v.model;}
    pending64=i;next64=0;waitUntil64=now+3.5;
    util::log("Shades Up: Num5 actor=%d item=%08X cat=%08X target=%d",i,id,v.eyes[0].cat,want64);
}
void primaryTick75(double now,bool scene=false,bool camera=false){
    const bool locked=scene||camera;
    if(now<next64)return;
    next64=now+(locked?.10:live.rig.start67?.054:.135);
    const int i=who();const bool pending=pending64>=0;
    if(pending&&(i!=pending64||now>waitUntil64)){
        pending64=-1;drop64();
        util::log("Shades Up: no matching stable pose in time. Unchanged.");
        util::notify(tr("未确认切换，已取消本次操作","No stable compatible mount. Unchanged."));return;
    }
    if(i<0||(!pending&&!prefs[i].enabled)){if(live.acquired)drop64();return;}
    View v;
    if(!read(v,false,-1,!pending)||v.lead!=i||v.eyes[0].item!=(pending?live.item:prefs[i].item)){
        if(v.hat||v.gear.ambiguous||v.ready)shadePose::forget29(i);
        if(pending&&(live.rig.start67||live.context.custom())){
            pending64=-1;drop64();
            util::notify(tr("造型或角色状态改变，已取消切换","Appearance or player state changed. Cancelled."));
        }else if(pending){live.acquired=false;shadePose::release();}
        else if(live.acquired)drop64();else shadePose::release();
        return;
    }
    // Only an unconfirmed manual change can be cancelled by an automatic clip.
    // Keep the verified, selected frame in place during spontaneous gestures.
    if(pending&&!live.rig.start67&&(!locked||nativeActor718==v.p)&&originalPlaying718(v.p)){
        nativeActor718=v.p;
        pending64=want64=-1;drop64();
        next64=now+.08;return;
    }
    nativeActor718={};
    const bool sameSelection=i==live.lead&&v.model==live.model&&v.p==live.ped&&v.eyes[0].item==live.item;
    // A manual gesture belongs to one exact outfit. The static lock
    // belongs to a protagonist and the selected piece across all outfits.
    if(pending&&(!live.gear.same(v.gear)||!v.context.permits(live.context,sameSelection,true))){
        if(pending||live.acquired){
            util::log("Shades Up: appearance change, releasing actor=%d outfit=%08X look=%d",i,v.context.outfit,v.context.look);
            pending64=-1;drop64();
            if(pending)util::notify(tr("角色或套装已变更，请重新按 5","Player or outfit changed. Press 5 again."));
        }
        return;
    }
    if(live.acquired&&(!sameSelection||!live.gear.same(v.gear)))drop64();
    if(live.acquired&&!pending)live.context=v.context;
    if(!live.acquired){
        if(!acquire64(v,live,now,pending&&now+.21>=waitUntil64)){
            next64=now+(locked?.08:pending?.20:.18);
            if(!pending)waitUntil64=now+25;
            return;
        }
    }
    if(locked&&(!sceneRig78(live.rig,i)||pending)){drop64();pending64=-1;return;}
    if(pending&&want64<0)want64=int(!live.rig.raised);
    const bool up=pending?want64==1:high64[i];
    if(live.rig.start67){
        const auto t=shadePose::clock67();
        sample67(live);
        if(metrics67.native&15){
            // Drop both procedural arm and static mount while a game-owned
            // gesture is in progress. Do not commit an unconfirmed endpoint.
            nativeActor718=v.p;pending64=want64=-1;
            drop64();next64=now+.08;return;
        }
        if(t<live.rig.start67||t-live.rig.start67>=shadePose::motionMs718||!freeHands67(v))
            finish67(live,t>=live.rig.start67+shadePose::motionMs718?"done":"interrupted");
    }
    // Freeze the target during the hand sweep. External edits are reflected
    // within one poll after the sweep. No writes to either native endpoint.
    if(up&&!live.rig.start67&&now>=settings.pollAt)settings.reload(now);
    const auto fit=settings.get(i,v.gear.scalp);
    shadePose::Pair63 display{live.pair.low,shadePose::anchor(shadePose::mountFor(i,fit.kind),fit.delta)};
    if(!hair65::display691(display)){
        pending64=-1;drop64();next64=now+1.5;return;
    }
    if(!locked&&up&&!pending&&live.confirmed&&!live.rig.start67&&v.gear.scalp)editor.show(i,v.gear.scalp,fit);
    else editor={};
    if(live.applied68!=fit.kind||!shadePose::at68(display.high,live.shown)){
        if(live.applied68>=0){live.report=now+.24;live.since=now;}
        live.applied68=fit.kind;
        live.shown=display.high;
        util::log("Shades Up target key=%s fit=%s glass=%08X up=%d high=%.3f,%.3f,%.3f",
            fitKey(i,v.gear.scalp).c_str(),encodeFit(fit).c_str(),live.item,int(up),
            display.high.p[0]*1000.,display.high.p[1]*1000.,display.high.p[2]*1000.);
    }
    // Start every descent at the frame that is actually on the forehead,
    // including an immediate toggle made during a hairstyle change.
    if(!up&&live.rig.raised&&hair65::display691({display.low,live.origin68}))
        display.high=live.origin68;
    if(locked&&(who()!=i||game::me()!=v.p||persistent75(i)!=v.p||persistent75(1-i)==v.p||game::modelOf(v.p)!=v.model||
              bool(PED::IS_PED_MALE(v.p))!=bool(i)||!prefs[i].selected(live.item))){
        drop64();return;
    }
    auto binding=live.rig;
    if(!pending&&!binding.start67&&prefs[i].selected(live.item)){
        binding.selectedLead=i;binding.selectedDef=v.eyes.front().def;binding.selectedItem=live.item;
    }
    binding.inScene78=scene;
    binding.photoReady=!pending&&!live.rig.start67&&live.confirmed&&live.verifiedRaised==up&&
        shadePose::at68(up?display.high:display.low,live.verifiedAim.high);
    const auto aim=shadePose::aim64(display,up);
    if(!(scene?shadePose::enableScenePrimary(v.p,aim,binding):shadePose::enable64(aim,binding))){
        if(live.rig.start67){drop64();pending64=-1;return;}
        if(pending){live.acquired=false;shadePose::release();}else drop64();
        next64=now+(locked?.08:.14);return;
    }
    if(!live.rig.start67&&now>=live.report){
        const auto totalCalls=shadePose::calls();
        const auto passes=totalCalls-live.calls;
        shadePose::Frame f;
        int endpoint=-1;
        if(shadePose::observe(f))for(auto& p:f.points)if(p.bone==live.rig.root&&p.parent==live.rig.parent&&p.slot==live.rig.slot){
            endpoint=shadePose::endpoint64(p);break;
        }
        const auto& expected=up?display.high:display.low;
        const bool measured=f.mounted&&hair65::sameRig(shadePose::match64(f),live.rig);
        const bool ok=measured&&shadePose::verified64(passes,endpoint,up)&&shadePose::at68(f.mount,expected);
        if(!ok||pending||!live.confirmed||now-live.since<1.0){
            util::log("Shades Up check actor=%d hair=%08X up=%d mount=%.3f,%.3f,%.3f error=%.3fmm/%.3fdeg ok=%d grid=%d",
                i,v.gear.scalp,int(up),f.mount.p[0]*1000.,f.mount.p[1]*1000.,f.mount.p[2]*1000.,
                measured?shadePose::millimetres(f.mount,expected):-1.f,measured?shadePose::degrees(f.mount,expected):-1.f,int(ok),shadePose::mountFor(i,fit.kind));
        }
        if(ok){
            live.since=now;
            live.confirmed=true;
            live.verifiedRaised=up;live.verifiedAim=shadePose::aim64(display,up);
            if(!locked&&up&&v.gear.scalp)editor.show(i,v.gear.scalp,fit);
            if(pending){
                pending64=-1;prefs[i]={live.item,true};high64[i]=up;store64();
                // The last frame of a gesture may be followed by an instant
                // transition to photo mode. Seal this exact verified endpoint
                // now, without waiting for a fresh polling interval.
                if(!live.rig.start67&&v.eyes[0].def){
                    auto finalBinding=live.rig;
                    finalBinding.selectedLead=i;
                    finalBinding.selectedItem=live.item;
                    finalBinding.selectedDef=v.eyes[0].def;
                    finalBinding.photoReady=true;
                    shadePose::enable64(live.verifiedAim,finalBinding);
                }
                util::log("Shades Up: verified actor=%d item=%08X raised=%d",i,live.item,int(up));
                util::notify(up?tr("眼镜已推到额头","Glasses raised."):tr("眼镜已放到鼻梁","Glasses lowered."));
            }
        }else if(locked){
            // No readback, no permission to bridge a pause. Re-observe
            // a rebuilt skeleton without dropping the saved preference.
            live.confirmed=false;
            if(!measured){drop64();next64=now+.12;return;}
        }else if(!pending&&now-live.since>5.0){
            // Loading or a dropped pose callback cannot revoke the user's choice.
            util::log("Shades Up: retry actor=%d after missed pose. Selection preserved.",i);
            drop64();next64=now+.14;return;
        }
        live.report=now+(locked?(ok?1.0:.35):(ok?4.0:.56));
        live.calls=totalCalls;
    }
}
#include "photo_hold.inc"
#include "story_glasses.inc"
// This path never plays a hand animation or authorizes a different item.
// Keep the VISE scene bit reserved for a real cutscene, even when the
// camera / loss of control needs the stricter two-lead scene checks.
struct MotionLock710 {
    unsigned mode=0;
    double checkAt=0;
    static unsigned state(int actor){
        if(actor<0||actor>1)return 0;
        if(CAM::IS_CINEMATIC_CAM_RENDERING())return 1;
        if(!CAM::IS_GAMEPLAY_CAM_RENDERING())return 2;
        if(!PLAYER::IS_PLAYER_PLAYING(game::player()))return 3;
        const auto p=game::me();
        if(!alive(p))return 0;
        if(PED::IS_PED_RAGDOLL(p)||PED::IS_PED_SWIMMING(p)||PED::IS_PED_DIVING(p))return 4;
        return 0;
    }
    void set(unsigned next,double now){
        if(mode==next)return;
        if(mode||live.acquired||companion75.slot.acquired)
            util::log("Shades Up motion lock mode=%u previous=%u",next,mode);
        mode=next;checkAt=now+.4;
        next64=companion75.next=0;
    }
    void update(double now,int actor){
        const auto current=state(actor);
        set(current,now);
        if(current){
            if(pending64>=0||live.rig.start67){
                drop64();pending64=want64=-1;next64=0;
            }
            if(!game::nativeOk(0x5729033625EDA6F2ull)||CAM::IS_SCREEN_FADED_OUT()||
               STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS()){
                releaseBoth75();next64=companion75.next=now+.08;return;
            }
        }
        primaryTick75(now,false,current!=0);
        companion75.tick(now,false,current!=0);
        if(current&&now>=checkAt){
            util::log("Shades Up motion check mode=%u actor=%d atTarget=%d/%d",
                current,actor,PhotoGate76::atTarget(live,false),PhotoGate76::atTarget(companion75.slot,true));
            checkAt=now+10.;
        }
    }
} motion710;

#include "continuity29.inc"
void tick(double now){
    start64();
    const unsigned rebuild=shadePose::resetRequests29();
    if(!rebuild&&now<next64&&now<companion75.next)return;
    const int actor=who();
    if((prefs[0].enabled||prefs[1].enabled)&&continuity29.update(now,actor,rebuild))return;
    if(companion75.driver>=0&&actor!=companion75.driver){
        companion75.reset();
        if(live.acquired&&live.lead!=actor){drop64();pending64=-1;}
        next64=0;
    }
    if(storyGlasses78(now,actor)){motion710.mode=0;return;}
    if(photoGate76.update(now,actor)){if(photoHold76)motion710.mode=0;return;}
    motion710.update(now,actor);
}
void rows(ui::Menu& m){
    m.action(tr("眼镜上下切换 · 小键盘 5","Raise or lower glasses (Num 5)"),
        tr("只切换当前角色。同伴保留自己上次选的位置。推到额头后可在下方微调。","Change only your glasses. Your partner keeps their last position."),
        []{key();}).saveAs("Shades Up - Toggle glasses");
    m.action(tr("推镜手势","Hand gesture"),tr("本局可关闭抬手动作，保留眼镜切换。","Toggle the hand gesture for this session."),
        []{gestureEnabled67=!gestureEnabled67;})
        .val([]{return std::string(gestureEnabled67?tr("开","On"):tr("关","Off"));}).saveAs("Toggle reach");
    m.action(tr("恢复游戏自动推拉眼镜","Release glasses lock"),
        tr("取消当前角色的锁定，保留各发型的微调。","Clear the lock and keep all adjustments."),
        []{reset64();}).saveAs("Reset Glasses Position");
    m.action(tr("当前发型档位","Hairstyle fit"),
        tr("星号表示已单独保存。确认可将此发型切到另一档的初始位置。","A star marks a custom fit. Select to use the other preset for this hairstyle."),
        []{edit(Edit::Switch);}).val([]{return editor.caption();}).saveAs("Switch fit for this hairstyle");
    m.action(tr("恢复此发型默认","Reset this hairstyle"),
        tr("仅清除当前角色这款发型的微调与档位选择。","Reset only this character and hairstyle."),
        []{edit(Edit::Reset);}).saveAs("Reset hairstyle fit");
    m.real(tr("镜架高度","Frame height"),&editor.up,.5f*Offset::minUp,.5f*Offset::maxUp,.5f,"%.1f mm",
        tr("推到额头后调节。向右抬高，范围 -2 至 +4 毫米，每步 0.5。仅保存此发型。","Raise first. Right moves up by 0.5 mm. This hairstyle saves automatically."),
        []{edit(Edit::Height);}).noSave().saveAs("Frame height");
    m.real(tr("镜架前移","Frame forward"),&editor.front,.5f*Offset::minFront,.5f*Offset::maxFront,.5f,"%.1f mm",
        tr("向右远离头发，向左贴近。范围 -3 至 +8 毫米，每步 0.5。换眼镜仍保留。","Right moves out, left moves in. Each step is 0.5 mm. Applies to any pair on this hairstyle."),
        []{edit(Edit::Forward);}).noSave().saveAs("Frame forward");
    m.real(tr("镜架倾角","Frame tilt"),&editor.tilt,.5f*Offset::minTilt,.5f*Offset::maxTilt,1.f,"%.1f°",
        tr("左右调整镜片俯仰。0° 在正中，保留原角度。两边各 12 格，每格 1°。","Adjust from -12 to +12 degrees in 1 degree steps. Zero restores the preset angle."),
        []{edit(Edit::Tilt);}).noSave().saveAs("Frame tilt");
}
} // namespace shadesUp
