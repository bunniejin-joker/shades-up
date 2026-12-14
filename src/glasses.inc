// Toggle only the verified eyewear mount. Never clear an outfit or wear a different piece.
namespace shadesUp {
using Key=metaped::PieceKey;
struct Lens {
    uint32_t cat=0, item=0;
    Key key{};
    uint64_t def=0;
};
struct View {
    int lead=-1, gender=-1;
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
bool photoHold76=false;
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
    if(PED::IS_PED_RAGDOLL(v.p))return stop("ragdoll","等主角站稳再按 5","Wait for the actor to recover.");
    if(PED::IS_PED_SWIMMING(v.p)||PED::IS_PED_DIVING(v.p))return stop("water","游泳或潜水时暂停推眼镜","Unavailable while swimming or diving.");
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
    v.gender=metaped::bodyGender(v.p);
    for(const auto& w:list) {
        v.gear.add(w.cat,w.item,w.keyAt>=0,w.keyAt>=0?w.key.lo:0,w.keyAt>=0?w.key.hi:0);
        if(cover(w.cat)){v.hat=true;continue;}
        if(!lens(w.cat))continue;
        Lens x{w.cat,w.item,w.keyAt>=0?w.key:Key{},w.def};
        if(!contains(v,x))v.eyes.push_back(x);
    }
    v.gear.finish();
    if(v.gear.ambiguous)return stop("scalp","发型正在切换，稍等一会儿","Hair change in progress.");
    const auto candidates=v.eyes.size();
    const bool ok=primary64(v.eyes);
    if(manual)util::log("Shades Up: read actor=%d outfit=%08X look=%d parts=%zu hairPart=%08X eyes=%zu item=%08X hat=%d",
         v.lead,v.context.outfit,v.context.look,list.size(),v.gear.scalp,candidates,ok?v.eyes[0].item:0u,int(v.hat));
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
    bool acquired=false,confirmed=false;
    shadePose::Pair63 verifiedAim{};
    bool verifiedRaised=false;
    shadePose::Point origin68{};
    int applied68=-1;
    shadePose::Point shown{};
};
Live64 live;
double next64=0,waitUntil64=0;
int pending64=-1;
#include "reach67_ui.inc"
#include "glasses_fit.inc"
std::wstring file64(){return util::dataDir()+L"shades_up_state.ini";}
void store64(){
    util::Ini ini;
    for(int i:{0,1}){
        std::string k=i?"jason":"lucia";
        ini.set(k,util::fmt("%08X",prefs[i].item));ini.seti(k+"_on",int(prefs[i].enabled));
        ini.seti(k+"_raised",int(high64[i]));
    }
    ini.saveSoon(file64(),"# One selected pair per protagonist. Only native-compatible eyewear.\n");
}
// Wardrobe hair previews can leave an older hairstyle ID in the outfit field.
// Allow re-binding to the SAME selected glasses only in a known hair context.
// Never expand this permission to an active look, scripted outfit or pending action.
bool hairContext69(const View& v){
    return v.context.look<0&&v.context.outfit&&hair65::catalog69(v.lead,v.context.outfit)&&
        hair65::catalog69(v.lead,v.gear.scalp)&&!v.hat&&!v.gear.ambiguous;
}
struct Stable69 {
    int lead=-1;Ped ped{};uint64_t model=0;uint32_t item=0;
    hair65::Gear gear;shadePose::LookContext64 context{};
    double seen=0;
    bool ready(const View& v,double now){
        if(lead==v.lead&&ped==v.p&&model==v.model&&item==v.eyes[0].item&&
           context.sameAs(v.context)&&gear.same(v.gear)&&now>=seen&&now-seen<=.65){
            return now-seen>=.18;
        }
        lead=v.lead;ped=v.p;model=v.model;item=v.eyes[0].item;gear=v.gear;context=v.context;seen=now;
        return false;
    }
} stable69;
void drop64();
void start64(){
    if(loaded)return;
    loaded=true;
    stable69={};
    settings.reload(util::now());
    util::Ini ini;
    if(ini.load(file64())){
        for(int i:{0,1}){
            std::string k=i?"jason":"lucia";auto value=ini.get(k);
            high64[i]=ini.geti(k+"_raised",1)==1;
            unsigned item=0;
            if(value.size()==8&&sscanf(value.c_str(),"%8X",&item)==1&&item!=0)
                prefs[i]={item,ini.geti(k+"_on",0)==1};
        }
    }
    util::log("Shades Up 0.1.0-beta.1 ready: per-hair fit, Num5. Jason=%08X/%d Lucia=%08X/%d",
        prefs[1].item,int(prefs[1].enabled),prefs[0].item,int(prefs[0].enabled));
}
void drop64(){
    stable69={};finish67(live,"cancelled");
    shadePose::release();live={};editor={};
}
void releaseBoth75();
void allOff64(){
    start64();releaseBoth75();pending64=-1;
    prefs[0].enabled=prefs[1].enabled=false;store64();
}
void reset64(){
    int i=who();if(i<0)return;
    start64();drop64();pending64=-1;prefs[i]={};store64();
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
        // A raised frame has no measured nose pose. Use this character’s reference.
        if(rig.raised||(v.lead==0&&shadePose::at68(f.mount,shadePose::reference64().low)))l.pair=ref;
        if(!partner&&rig.raised&&live.acquired&&live.confirmed&&live.ped==v.p&&live.lead==v.lead&&
           live.model==v.model&&live.item==v.eyes.front().item&&live.gear.same(v.gear)&&
           live.context.sameAs(v.context)&&hair65::sameRig(rig,live.rig)&&
           live.applied68>0&&shadePose::at68(f.mount,live.shown)){
            l.pair=live.pair;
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
    start64();const double now=util::now();
    if(companion75.slot.acquired&&companion75.slot.lead==who())companion75.reset();
    if(now-lastUser<.26||live.rig.start67)return;
    lastUser=now;
    if(pending64>=0&&pending64==who()){pending64=-1;drop64();return util::notify(tr("已取消本次锁定","Cancelled."));}
    View v;
    if(!read(v,true))return;
    const int i=v.lead;
    const auto id=v.eyes[0].item;
    // Sample before release. If a game animation is between the two endpoints,
    // wait for a stable pose and commit only after the requested side is read back.
    Live64 current;
    bool stable=acquire64(v,current,now,true);
    want64=stable?int(!current.rig.raised):-1;
    drop64();
    if(stable){
        live=current;
        request67(v,live,now);
    }
    else {live.gear=v.gear;live.context=v.context;live.lead=i;live.item=id;live.ped=v.p;live.model=v.model;}
    pending64=i;next64=0;waitUntil64=now+3.5;
    util::log("Shades Up: Num5 actor=%d item=%08X cat=%08X target=%d",i,id,v.eyes[0].cat,want64);
}
void primaryTick75(double now){
    if(now<next64)return;
    next64=now+(live.rig.start67?.054:.135);
    const int i=who();const bool pending=pending64>=0;
    if(pending&&(i!=pending64||now>waitUntil64)){
        pending64=-1;drop64();
        util::log("Shades Up: no matching stable pose in time. Unchanged.");
        util::notify(tr("未确认切换，已取消本次操作","No stable compatible mount. Unchanged."));return;
    }
    if(i<0||(!pending&&!prefs[i].enabled)){if(live.acquired)drop64();return;}
    View v;
    if(!read(v,false)||v.lead!=i||v.eyes[0].item!=(pending?live.item:prefs[i].item)){
        stable69.lead=-1;
        if(pending&&(live.rig.start67||live.context.custom())){
            pending64=-1;drop64();
            util::notify(tr("造型或角色状态改变，已取消切换","Appearance or player state changed. Cancelled."));
        }else if(pending){live.acquired=false;shadePose::release();}
        else if(live.acquired)drop64();else shadePose::release();
        return;
    }
    const bool sameSelection=i==live.lead&&v.model==live.model&&v.p==live.ped&&v.eyes[0].item==live.item;
    const bool byHair=!pending&&prefs[i].selected(v.eyes[0].item)&&hairContext69(v);
    if((pending&&!live.gear.same(v.gear))||(!byHair&&!v.context.permits(live.context,sameSelection,pending))){
        stable69.lead=-1;
        if(pending||live.acquired){
            util::log("Shades Up: appearance change, releasing actor=%d outfit=%08X look=%d",i,v.context.outfit,v.context.look);
            pending64=-1;drop64();
            if(pending)util::notify(tr("角色或套装已变更，请重新按 5","Player or outfit changed. Press 5 again."));
        }
        return;
    }
    if(live.acquired&&(!sameSelection||!v.context.sameAs(live.context)||!live.gear.same(v.gear)))drop64();
    if(!live.acquired){
        if(!pending&&!stable69.ready(v,now))return;
        if(!acquire64(v,live,now,pending&&now+.21>=waitUntil64)){
            next64=now+(pending?.20:1.5);
            if(!pending)waitUntil64=now+25;
            return;
        }
    }
    if(pending&&want64<0)want64=int(!live.rig.raised);
    const bool up=pending?want64==1:high64[i];
    if(live.rig.start67){
        const auto t=shadePose::clock67();
        if(t<live.rig.start67||t-live.rig.start67>=1550||!freeHands67(v)){
            sample67(live);finish67(live,t>=live.rig.start67+1550?"done":"interrupted");
        }else sample67(live);
    }
    // Freeze the target during the hand sweep. External edits are reflected
    // within one poll after the sweep. No writes to either native endpoint.
    if(up&&!live.rig.start67&&now>=settings.pollAt)settings.reload(now);
    const auto fit=settings.get(i,v.gear.scalp);
    shadePose::Pair63 display{live.pair.low,shadePose::anchor(shadePose::mountFor(i,fit.kind),fit.delta)};
    if(!hair65::display691(display)){
        pending64=-1;drop64();next64=now+1.5;return;
    }
    if(up&&!pending&&live.confirmed&&!live.rig.start67&&v.gear.scalp)editor.show(i,v.gear.scalp,fit);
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
    auto binding=live.rig;
    binding.photoReady=!pending&&!live.rig.start67&&live.confirmed&&live.verifiedRaised==up&&
        shadePose::at68(up?display.high:display.low,live.verifiedAim.high);
    if(!shadePose::enable64(shadePose::aim64(display,up),binding)){
        if(live.rig.start67){drop64();pending64=-1;return;}
        if(pending){live.acquired=false;shadePose::release();}else drop64();
        next64=now+.32;return;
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
            if(up&&v.gear.scalp)editor.show(i,v.gear.scalp,fit);
            if(pending){
                pending64=-1;prefs[i]={live.item,true};high64[i]=up;store64();
                util::log("Shades Up: verified actor=%d item=%08X raised=%d",i,live.item,int(up));
                util::notify(up?tr("眼镜已推到额头","Glasses raised."):tr("眼镜已放到鼻梁","Glasses lowered."));
            }
        }else if(!pending&&now-live.since>5.0){
            // Loading or a dropped pose callback cannot revoke the user's choice.
            util::log("Shades Up: retry actor=%d after missed pose. Selection preserved.",i);
            drop64();next64=now+1.25;return;
        }
        live.report=now+(ok?4.0:.56);
        live.calls=totalCalls;
    }
}
#include "photo_hold.inc"
void tick(double now){
    start64();
    if(now<next64&&now<companion75.next)return;
    const int actor=who();
    if(companion75.driver>=0&&actor!=companion75.driver){
        companion75.reset();
        if(live.acquired&&live.lead!=actor){drop64();pending64=-1;}
        next64=0;
    }
    if(photoGate76.update(now,actor))return;
    primaryTick75(now);
    companion75.tick(now);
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
