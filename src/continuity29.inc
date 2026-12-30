// Independent of which protagonist is currently controllable. Handles
// transfer, fades, cutaway shots, a missing partner rig, and camera return.
// Existing locks survive short gaps. Only the game thread can start a new
// lock, and only after a full wardrobe + protagonist identity check.
struct Continuity29 {
    double poll[2]{},report=0;
    int previous=-2;
    bool switching=false;
    unsigned retries=0;
    void restore(int i,int controlled,double now,bool transfer){
        if(i<0||i>1||!prefs[i].enabled||!prefs[i].item||pending64==i||now<poll[i])return;
        poll[i]=now+(transfer?.06:.13);
        if(jobs::busy()||g_keep||wearlook::active()||wearlook::anyOn()||game::transformed())return;
        View v;v.lead=i;v.p=persistent75(i);
        if(v.p==Ped{}||!alive(v.p)){if(!transfer)poll[i]=now+.28;return;}
        if(persistent75(1-i)==v.p||bool(PED::IS_PED_MALE(v.p))!=bool(i)){
            shadePose::forget29(i);return;
        }
        v.model=game::modelOf(v.p);
        if(!v.model)return;
        std::vector<metaped::Worn> worn;
        std::string why;
        if(!metaped::canWear(&why)||!metaped::worn(v.p,&worn,&why)||worn.empty())return;
        resolve79(v,worn);v.gear.finish();
        if(v.hat||v.gear.ambiguous||!primary64(v.eyes)||!prefs[i].selected(v.eyes.front().item)){
            shadePose::forget29(i);return;
        }
        const auto& e=v.eyes.front();
        if(!e.def)return;
        const auto fit=settings.get(i,v.gear.scalp);
        const int grid=shadePose::mountFor(i,fit.kind);
        const auto ref=shadePose::baseFor(grid);
        shadePose::Pair63 pair{ref.low,shadePose::anchor(grid,fit.delta)};
        if(!hair65::display691(pair))return;
        shadePose::Rig64 rig{};
        const bool up=high64[i];
        if(!shadePose::known29(v.p,i,shadePose::aim64(pair,up),rig))return;
        const auto key=hair65::noseKey(i,v.model,e.item,v.gear,rig);
        shadePose::Point low;
        if(!key.empty()&&hair65::decode(noseCache.get(key),low)&&hair65::usablePair({low,ref.high},ref)){
            pair.low=low;
        }
        if(!hair65::display691(pair)||!sceneRig78(rig,i)||persistent75(i)!=v.p||
           game::modelOf(v.p)!=v.model||persistent75(1-i)==v.p||!prefs[i].selected(e.item))return;
        rig.selectedLead=i;rig.selectedItem=e.item;rig.selectedDef=e.def;
        rig.inScene78=scene78;rig.photoReady=false;
        const auto choice=shadePose::aim64(pair,up);
        if(shadePose::retain29(v.p,choice,rig,controlled==i?0:1))++retries;
    }
    bool update(double now,int actor,unsigned request){
        const bool transfer=STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS()||actor<0||CAM::IS_SCREEN_FADED_OUT();
        const bool changed=transfer!=switching||actor!=previous;
        if(changed){
            poll[0]=poll[1]=next64=companion75.next=0;
            if(transfer||actor!=previous){
                photoGate76.leave(now);photoGate76={};photoHold76=false;
                pending64=want64=-1;releaseBoth75();nativeActor718={};
            }
            previous=actor;switching=transfer;
        }
        if(now>=report||changed){
            shadePose::report29();
            if(retries)util::log("Shades Up: static refreshes=%u transfer=%d lead=%d",retries,int(transfer),actor);
            retries=0;report=now+30.0;
        }
        if(g_keep||wearlook::active()||wearlook::anyOn()||game::transformed()){
            shadePose::forget29(0);shadePose::forget29(1);
            return false;
        }
        for(int i=0;i<2;++i){
            if(!prefs[i].enabled||!prefs[i].item||pending64==i)continue;
            if(request&(1u<<i)){
                poll[i]=0;
                if(i==actor)next64=0;else companion75.next=0;
            }
            const bool missing=i==actor?!live.acquired:!companion75.slot.acquired;
            if(transfer||changed||(request&(1u<<i))||missing)
                restore(i,actor,now,transfer);
        }
        if(transfer){next64=companion75.next=now+.05;return true;}
        return false;
    }
} continuity29;
