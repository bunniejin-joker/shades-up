// One manual gesture per Num5 press. The ordinary on/off toggle remains available
// while busy; a physical gesture never starts on a restored preference or automatic lock.
bool gestureEnabled67=true;
Ped nativeActor718{};
struct Metrics67 {
    int points=0, probes=0;
    float start=-1, nearest=-1, latest=-1;
    unsigned native=0;
};
Metrics67 metrics67;
bool freeHands67(const View& v){
    return PLAYER::IS_PLAYER_PLAYING(game::player())&&
        !PLAYER::IS_PLAYER_FREE_AIMING(game::player())&&
        !PED::IS_PED_IN_ANY_VEHICLE(v.p,FALSE,FALSE,FALSE)&&
        PED::IS_PED_ON_FOOT(v.p)&&!PED::IS_PED_SHOOTING(v.p)&&!PED::IS_PED_IN_MELEE_COMBAT(v.p)&&
        !PED::IS_PED_FALLING(v.p)&&!PED::IS_PED_JUMPING(v.p)&&
        !PED::IS_PED_CLIMBING(v.p)&&!TASK::IS_PED_SPRINTING(v.p)&&
        !PED::IS_PED_RUNNING_MOBILE_PHONE_TASK(v.p,FALSE)&&
        !PED::IS_PED_USING_ANY_SCENARIO(v.p,FALSE)&&
        !TASK::IS_PED_RUNNING_TASK_ITEM_INTERACTION(v.p,FALSE)&&
        ENTITY::GET_ENTITY_SPEED(v.p)<2.1f;
}
// Query the one-handed transitions by name even if the streaming query is negative.
// The item's own references need not have been requested by this script.
// bit 0,1: left raise,lower. bit 2,3: right raise,lower. 4,5: loaded.
int original67(Ped p){
    if(!game::nativeOk(0x593B6EB7211B62A3ull))return -1;
    constexpr unsigned dict[]={0xB22E4D6Du,0xD2AE6B6Eu};
    constexpr unsigned clip[]={0x70E93427u,0xBC9A3EF8u};
    int flags=0;
    for(int i=0;i<2;i++){
        if(game::nativeOk(0xFF64BF35D8009017ull)&&STREAMING::HAS_ANIM_DICT_LOADED(int(dict[i])))flags|=16<<i;
        for(int j=0;j<2;j++)if(ENTITY::IS_ENTITY_PLAYING_ANIM(p,int(dict[i]),int(clip[j]),3))flags|=1<<(i*2+j);
    }
    return flags;
}
bool originalPlaying718(Ped p){
    const int bits=original67(p);
    return bits>=0&&(bits&15)!=0; // a loaded dictionary alone is not a gesture
}
void sample67(const Live64& l){
    auto& m=metrics67;
    float left=-1,right=-1;
    if(shadePose::hands66(l.rig,left,right)&&left>=0&&left<2000){
        if(m.points==0)m.start=left;
        if(m.nearest<0||m.nearest>left)m.nearest=left;
        m.latest=left;++m.points;
    }
    const int bits=original67(l.ped);
    if(bits>=0){++m.probes;m.native|=unsigned(bits);}
}
void finish67(Live64& l,const char* why){
    if(!l.rig.start67)return;
    auto& m=metrics67;
    util::log("Shades Up reach %s item=%08X target=%d samples=%d wrist_mm=%.0f,%.0f,%.0f native=%02X probes=%d",
        why,l.item,want64,m.points,m.start,m.nearest,m.latest,m.native,m.probes);
    shadePose::report67();
    l.rig.start67=0;
}
void request67(const View& v,Live64& l,double now){
    if(!gestureEnabled67||!l.acquired||!freeHands67(v)){
        util::log("Shades Up ordinary toggle: disabled, pose unavailable or activity in progress");
        return;
    }
    l.rig.start67=shadePose::clock67();
    if(!l.rig.start67)return;
    metrics67={};sample67(l);
    // A natural gesture may already be in progress. Do not put two gestures on top of each other.
    if((metrics67.native&15)!=0||(metrics67.start>=0&&metrics67.start<330)){
        finish67(l,"busy");return;
    }
    l.report=now+.09+.001*shadePose::motionMs718;
    util::log("Shades Up request actor=%d hair=%08X glass=%08X up=%d measured=%d",l.lead,v.gear.scalp,l.item,want64,int(l.exact));
}

