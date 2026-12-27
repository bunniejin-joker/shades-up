// The companion has a second, static mount. No gestures, wardrobe changes,
// player input, ped creation or profile writes are performed here.
struct Companion75 {
    Live64 slot;
    double next=0,reportAt=0;
    unsigned long writes=0;
    int driver=-1;
    void release(){
        if(slot.acquired)shadePose::releasePartner();
        slot={};
    }
    void reset(){
        release();next=0;driver=-1;
    }
    void pause(double now,const char* reason,int actor,uint32_t seen=0){
        const bool was=slot.acquired;
        release();
        if(was||now>=reportAt){
            util::log("Shades Up companion paused actor=%d reason=%s item=%08X",actor,reason,seen);
            reportAt=now+30;
        }
    }
    void tick(double now,bool scene=false,bool camera=false){
        const bool locked=scene||camera;
        if(now<next)return;
        next=now+(locked?.10:.14);
        const int whoNow=who();
        if(whoNow<0||STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS()||CAM::IS_SCREEN_FADED_OUT()){
            reset();next=now+.08;return;
        }
        const int i=1-whoNow;
        if(driver!=whoNow){reset();driver=whoNow;reportAt=0;next=now+(locked?.10:.14);}
        if(!prefs[i].enabled||!prefs[i].item){release();next=now+.30;return;}
        View v;
        if(!read(v,false,i,true)){
            pause(now,v.hat?"cover":v.p==Ped{}?"absent":"unavailable",i);
            if(v.p==Ped{})next=now+(locked?.14:.25);
            return;
        }
        const auto item=v.eyes.front().item;
        if(!prefs[i].selected(item)){shadePose::forget29(i);pause(now,"different glasses",i,item);return;}
        if(slot.acquired&&(slot.lead!=i||slot.item!=item||v.p!=slot.ped||v.model!=slot.model||
             !slot.gear.same(v.gear)))release();
        if(slot.acquired)slot.context=v.context;
        if(!slot.acquired){
            Live64 candidate;
            if(!acquire64(v,candidate,now,false,true)){
                pause(now,"mount",i,item);next=now+(locked?.08:.18);return;
            }
            const auto& r=candidate.rig;
            if(!sceneRig78(r,i)){pause(now,"rig",i,item);next=now+.5;return;}
            slot=std::move(candidate);
            writes=shadePose::partnerWrites();
        }
        const bool up=high64[i];
        if(up&&!live.rig.start67&&now>=settings.pollAt)settings.reload(now);
        const auto fit=settings.get(i,v.gear.scalp);
        const int grid=shadePose::mountFor(i,fit.kind);
        shadePose::Pair63 pair{slot.pair.low,shadePose::anchor(grid,fit.delta)};
        if(!up&&slot.rig.raised&&hair65::display691({pair.low,slot.origin68}))pair.high=slot.origin68;
        if(!hair65::display691(pair)){pause(now,"fit",i,item);return;}
        const auto& goal=up?pair.high:pair.low;
        if(slot.applied68!=grid||!shadePose::at68(goal,slot.shown)){
            slot.applied68=grid;slot.shown=goal;slot.confirmed=false;slot.since=now;
            slot.report=now+.27;slot.calls=shadePose::partnerCalls();writes=shadePose::partnerWrites();
            util::log("Shades Up companion bind actor=%d playing=%d item=%08X hair=%08X grid=%d up=%d goal=%.3f,%.3f,%.3f",
                i,whoNow,item,v.gear.scalp,grid,int(up),goal.p[0]*1000.,goal.p[1]*1000.,goal.p[2]*1000.);
        }
        // Recheck the persistent identities immediately before handing off the static pose.
        auto binding=slot.rig;
        binding.selectedLead=i;binding.selectedItem=item;binding.selectedDef=v.eyes.front().def;
        binding.inScene78=scene;
        binding.photoReady=slot.confirmed&&slot.verifiedRaised==up&&!slot.rig.start67&&
            shadePose::at68(goal,slot.verifiedAim.high);
        if((locked&&game::modelOf(v.p)!=v.model)||!partnerIdentity75(v.p,i)||!shadePose::enablePartner(v.p,shadePose::aim64(pair,up),binding)){
            pause(now,"rebind",i,item);next=now+(locked?.08:.34);return;
        }
        if(now<slot.report)return;
        const auto total=shadePose::partnerCalls(),applied=shadePose::partnerWrites();
        shadePose::Frame f;
        const bool observed=shadePose::observePartner(v.p,f)&&f.mounted;
        const auto r=observed?shadePose::match64(f):shadePose::Rig64{};
        const bool same=observed&&hair65::sameRig(r,slot.rig);
        const bool ok=same&&total!=slot.calls&&r.raised==up&&shadePose::at68(f.mount,goal);
        if(!slot.confirmed||!ok||now>=reportAt){
            util::log("Shades Up companion check actor=%d playing=%d hair=%08X up=%d mount=%.3f,%.3f,%.3f err=%.3fmm/%.3fdeg calls=%lu writes=%lu ok=%d",
                i,whoNow,v.gear.scalp,int(up),f.mount.p[0]*1000.,f.mount.p[1]*1000.,f.mount.p[2]*1000.,
                same?shadePose::millimetres(f.mount,goal):-1.f,same?shadePose::degrees(f.mount,goal):-1.f,
                total-slot.calls,applied-writes,int(ok));
            reportAt=now+30;
        }
        slot.calls=total;writes=applied;
        if(ok){slot.verifiedRaised=up;slot.verifiedAim=shadePose::aim64(pair,up);slot.confirmed=true;slot.since=now;slot.report=now+(locked?1.0:3.5);}
        else if(!same||(!slot.confirmed&&now-slot.since>2.5)){
            release();next=now+(locked?.12:.55);
        }else{
            if(slot.confirmed)slot.since=now;
            slot.confirmed=false;slot.report=now+.68;
        }
    }
} companion75;
