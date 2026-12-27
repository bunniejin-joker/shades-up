// The built-in photo camera can stop world time and animation delivery. Keep
// only the latest confirmed static endpoints. Never acquire a new subject here.
// This is a pause heuristic, not an API that identifies a photo-mode menu.
struct PhotoGate76 {
    uint32_t sample=0;
    double sampled=-1, lastPoll=-1, nextLog=0;
    bool haveSample=false, movingCamera=false, waiting=false;
    unsigned long primaryCalls=0, secondaryCalls=0;
    unsigned mask=0;
    struct Subject {
        Ped ped{};uint64_t model=0;
        bool matches(int actor,bool other) const {
            if(!model||actor<0||actor>1)return false;
            const auto p=other?persistent75(actor):game::me();
            return p==ped&&alive(p)&&persistent75(actor)==p&&persistent75(1-actor)!=p&&
                   game::modelOf(p)==model&&bool(PED::IS_PED_MALE(p))==bool(actor);
        }
    } paused[2];
    static void resumeChecks(double now){
        if(live.confirmed){live.since=now;live.report=now+.30;live.calls=shadePose::calls();}
        auto& other=companion75.slot;
        if(other.confirmed){other.since=now;other.report=now+.30;other.calls=shadePose::partnerCalls();}
    }
    void leave(double now){
        if(photoHold76){
            util::log("Shades Up photo exit mask=%u",mask);
            // No animation callbacks are required during the pause. Start a
            // new verification window once the world is advancing again.
            resumeChecks(now);
            next64=companion75.next=0;
        }
        photoHold76=false;mask=0;waiting=false;
    }
    bool keep(Live64& saved,int actor,bool secondary,bool publish){
        if(actor<0||actor>1||!saved.acquired||!saved.confirmed||saved.rig.start67||
           saved.lead!=actor||!prefs[actor].selected(saved.item)||
           saved.verifiedRaised!=high64[actor]||!shadePose::validMotion(saved.verifiedAim))return false;
        View v;
        if(!read(v,false,secondary?actor:-1,true)||v.lead!=actor||v.p!=saved.ped||
           v.model!=saved.model||v.eyes.front().item!=saved.item||
           !v.gear.same(saved.gear)||!paused[actor].matches(actor,secondary))return false;
        saved.context=v.context;
        if(!publish)return true;
        // Use the existing publisher and lifetime. It revalidates the rig,
        // target skeleton and ownership. No pose writes on the UI thread.
        auto binding=saved.rig;
        binding.photoReady=true;
        binding.selectedLead=actor;binding.selectedItem=saved.item;binding.selectedDef=v.eyes.front().def;
        if(secondary)return partnerIdentity75(v.p,actor)&&
            shadePose::enablePartner(v.p,saved.verifiedAim,binding);
        return who()==actor&&game::me()==v.p&&shadePose::enable64(saved.verifiedAim,binding);
    }
    static int atTarget(const Live64& s,bool other){
        if(!s.acquired||!s.confirmed)return -1;
        shadePose::Frame f;
        const bool ok=other?shadePose::observePartner(s.ped,f):shadePose::observe(f);
        if(!ok||!f.mounted||!hair65::sameRig(shadePose::match64(f),s.rig))return -1;
        return shadePose::at68(f.mount,s.verifiedAim.high)?1:0;
    }
    bool maintain(double now,int actor,bool other,bool publish){
        auto& saved=other?companion75.slot:live;
        if(keep(saved,actor,other,publish))return true;
        // Never acquire a stranger on a frozen frame. A previously checked
        // subject may recover its exact selected pair after a gear rebuild.
        if(publish&&paused[actor].matches(actor,other)&&prefs[actor].enabled){
            if(other)companion75.tick(now,false,true);
            else primaryTick75(now,false,true);
            return saved.acquired&&saved.confirmed&&prefs[actor].selected(saved.item);
        }
        if(other)companion75.release();else if(live.acquired)drop64();
        return false;
    }
    bool update(double now,int lead){
        if(lead<0||lead>1||pending64>=0||live.rig.start67||
           (!live.confirmed&&!companion75.slot.confirmed&&!photoHold76&&!waiting)){
            leave(now);*this={};return false;
        }
        if(lastPoll>=0&&now-lastPoll>1.0){
            // A completely suspended script cannot refresh any pose. Give
            // verified slots a short callback window on the first frame back.
            util::log("Shades Up photo tick gap=%.2fs",now-lastPoll);
            shadePose::report64();
            resumeChecks(now);
        }
        lastPoll=now;
        const bool gameplay=CAM::IS_GAMEPLAY_CAM_RENDERING();
        const bool custom=(live.confirmed&&live.context.custom())||
                          (companion75.slot.confirmed&&companion75.slot.context.custom());
        const bool leavingControl=gameplay&&custom&&!PLAYER::IS_PLAYER_PLAYING(game::player());
        const bool clockOk=game::nativeOk(0x582C0998B0981713ull);
        const uint32_t t=clockOk?uint32_t(MISC::GET_GAME_TIMER()):0;
        const bool flat=clockOk&&haveSample&&t==sample&&now-sampled>=.035;
        if(!clockOk||!haveSample||t!=sample||now<sampled){sample=t;sampled=now;haveSample=clockOk;}
        // Some hosts advance the global clock while freezing the world.
        const bool zero=(!gameplay||leavingControl)&&game::nativeOk(0xEB31C3C7A18DFDD6ull)&&MISC::GET_FRAME_TIME()==0.f;
        const bool still=flat||zero;
        if(gameplay&&!leavingControl&&!still){
            leave(now);movingCamera=false;return false;
        }
        const bool cut=STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS()||CAM::IS_SCREEN_FADED_OUT()||
            !game::nativeOk(0x5729033625EDA6F2ull)||
            // 1.0.2.1 maps this no-argument BOOL to the cutscene query.
            // The bundled SDK groups the unnamed wrapper under AUDIO.
            AUDIO::_0x5729033625EDA6F2();
        if(cut){
            util::log("Shades Up photo skipped: fade, switch or unavailable cutscene check");
            leave(now);releaseBoth75();movingCamera=true;
            next64=companion75.next=now+.09;return true;
        }
        // At entry the first sample can still include the last moving frame.
        // Recheck once inside the existing lease, without publishing anything.
        const bool pre=!still&&(!gameplay||leavingControl)&&!CAM::IS_CINEMATIC_CAM_RENDERING()&&
                       !waiting&&!movingCamera&&!photoHold76;
        if(!still&&!pre){
            if(waiting||photoHold76)util::log("Shades Up camera moving, keeping selected mount");
            leave(now);movingCamera=true;return false;
        }
        if(!waiting&&!photoHold76){
            paused[lead]=live.acquired?Subject{live.ped,live.model}:Subject{};
            const auto& second=companion75.slot;
            paused[1-lead]=second.acquired?Subject{second.ped,second.model}:Subject{};
        }
        waiting=pre;
        const bool entering=!pre&&!photoHold76;
        if(entering){
            photoHold76=true;primaryCalls=shadePose::calls();secondaryCalls=shadePose::partnerCalls();
            nextLog=now+.34;
            util::log("Shades Up photo enter gameplay=%d timerStopped=%d zeroFrame=%d actor=%d",
                int(gameplay),int(flat),int(zero),lead);
        }
        unsigned active=0;
        if(maintain(now,lead,false,!pre))active|=1u;
        if(maintain(now,1-lead,true,!pre))active|=2u;
        if(!pre){
            if(entering||active!=mask)util::log("Shades Up photo hold primary=%d companion=%d",int(active&1u),int(active>>1));
            mask=active;
            if(active&&now>=nextLog){
                const auto a=shadePose::calls(),b=shadePose::partnerCalls();
                util::log("Shades Up photo check calls=%lu/%lu atTarget=%d/%d",a-primaryCalls,b-secondaryCalls,
                    atTarget(live,false),atTarget(companion75.slot,true));
                primaryCalls=a;secondaryCalls=b;nextLog=now+4;
            }
        }
        next64=companion75.next=now+(pre?.045:.105);
        return true;
    }
} photoGate76;
