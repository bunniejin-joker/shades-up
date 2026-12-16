// A moving story camera is distinct from photo mode. A cutscene does not
// grant permission to find arbitrary actors or play an upper-body gesture.
// Only the stored pair on each original, independently validated lead may bind.
bool storyGlasses78(double now,int actor){
    static unsigned mask=0;
    static double report=0;
    if(!playingScene78()){
        if(!scene78)return false;
        scene78=false;
        util::log("Shades Up scene exit actor=%d mask=%u",actor,mask);
        // Leave both selected mounts intact across cuts. The next
        // update checks the real subjects, gear, item IDs and rigs again.
        PhotoGate76::resumeChecks(now);
        photoGate76={};photoHold76=false;next64=companion75.next=0;
        return false;
    }
    if(!scene78){
        scene78=true;mask=0;report=now+.48;
        photoGate76.leave(now);photoGate76={};
        editor={};next64=companion75.next=0;
        util::log("Shades Up scene enter actor=%d",actor);
    }
    if(pending64>=0||live.rig.start67){
        drop64();pending64=want64=-1;next64=0;
    }
    if(actor<0||actor>1||STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS()||CAM::IS_SCREEN_FADED_OUT()){
        if(live.acquired||companion75.slot.acquired)releaseBoth75();
        if(mask)util::log("Shades Up scene suspended actor=%d",actor);
        mask=0;next64=companion75.next=now+.08;
        return true;
    }
    primaryTick75(now,true);
    companion75.tick(now,true);
    const unsigned active=(live.acquired?1u:0u)|(companion75.slot.acquired?2u:0u);
    if(mask!=active){
        mask=active;report=now+.48;
        util::log("Shades Up scene bind actor=%d primary=%d companion=%d",actor,int(mask&1u),int(mask>>1));
    }
    if(mask&&now>=report){
        util::log("Shades Up scene check actor=%d atTarget=%d/%d",actor,
            PhotoGate76::atTarget(live,false),PhotoGate76::atTarget(companion75.slot,true));
        report=now+12.0;
    }
    return true;
}
