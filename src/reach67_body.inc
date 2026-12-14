// Same guarded bodyshape pose pass. Bind by names on the UI thread only.
struct Arm67 {
    int upper=-1,fore=-1,hand=-1,head=-1,bridgeParent=-1,right=-1,index=-1,knuckle=-1,little=-1;
    bool ok=false;
};
std::atomic<unsigned long> armFrames67{0},armTouch67{0},armBlocked67{0},armFallback67{0};
std::atomic<int> armFail67{0};
Arm67 bind67(const Skel& sk,const shadePose::Rig64& rig){
    Arm67 out;
    int upper=boneIndex(sk.obj,"skel_l_upperarm"),fore=boneIndex(sk.obj,"skel_l_forearm"),
        hand=boneIndex(sk.obj,"skel_l_hand");
    if(upper<0||fore<0||hand<0||parentOf(sk,fore)!=upper||parentOf(sk,hand)!=fore){
        armFail67.store(1);return {};
    }
    out.upper=slotOf(sk,upper);out.fore=slotOf(sk,fore);out.hand=slotOf(sk,hand);
    out.head=slotOf(sk,rig.head);out.bridgeParent=slotOf(sk,rig.parent);
    out.right=slotOf(sk,boneIndex(sk.obj,"skel_r_upperarm"));
    int wanted[]={out.upper,out.fore,out.hand,out.head,out.bridgeParent,out.right,rig.slot};
    for(int i=0;i<7;i++){
        if(wanted[i]<0||wanted[i]>=sk.n){armFail67.store(2);return {};}
        for(int j=0;j<i;++j)if(wanted[j]==wanted[i]){armFail67.store(3);return {};}
    }
    auto finger=[&](const char* name){
        const int bone=boneIndex(sk.obj,name);
        int current=bone;
        for(int j=0;current>=0&&current<int(sk.count)&&j<6;++j){
            current=parentOf(sk,current);
            if(current==hand)return slotOf(sk,bone);
        }
        return -1;
    };
    out.index=finger("skel_l_finger13");out.knuckle=finger("skel_l_finger11");
    out.little=finger("skel_l_finger41");out.ok=true;
    return out;
}
struct Last67 { uintptr_t owner=0; int slot=-1; reach67::Q value[3]{}; };
SRWLOCK historyLock67=SRWLOCK_INIT;
Last67 previous67;
bool hand67(const Arm67& arm,uintptr_t owner,uintptr_t buf,int n,const shadePose::Point& mount,reach67::Beat beat){
    using namespace reach67;
    if(!arm.ok)return false;
    auto local=[&](int s){return reinterpret_cast<float*>(buf+size_t(s)*48);};
    auto node=[&](int s){
        const float* p=local(n+1+s);
        return Node{rot(p),vec(p+4)};
    };
    const int slots[]={arm.upper,arm.fore,arm.hand};
    Input in;
    in.upper=node(arm.upper);in.fore=node(arm.fore);in.hand=node(arm.hand);
    in.head=node(arm.head);in.mountParent=node(arm.bridgeParent);
    for(int i=0;i<3;i++)in.local[i]=rot(local(slots[i]));
    // Repeated callbacks on the same unrefreshed pose must not accumulate rotations.
    if(!TryAcquireSRWLockShared(&historyLock67))return false;
    const auto last=previous67;
    ReleaseSRWLockShared(&historyLock67);
    if(last.owner==owner&&last.slot==arm.upper&&!std::memcmp(last.value,in.local,sizeof in.local))return false;
    const V sideLine=in.upper.p-node(arm.right).p;
    const float sign=dot(rotate(in.head.q,{0,0,1}),sideLine);
    if(!(length(sideLine)>.16f&&length(sideLine)<.75f&&std::abs(sign)>.055f)){armFail67.store(4);return false;}
    in.lateral=sign<0?-1.f:1.f;
    bool measured=false;
    if(arm.index>=0&&arm.knuckle>=0&&arm.little>=0){
        const auto end=node(arm.index);
        const V tip=rotate(inverse(in.hand.q),end.p+rotate(end.q,{.023f,0,0})-in.hand.p);
        const V across=rotate(inverse(in.hand.q),node(arm.knuckle).p-node(arm.little).p);
        if(tip.x>.085f&&length(tip)<.236f&&length(across)>.025f&&length(across)<.14f&&length(cross(tip,across))>.0025f){
            in.tipLocal=tip;in.acrossLocal=across;measured=true;
        }
    }
    if(!measured)++armFallback67;
    Output o;
    if(!solve(in,mount,beat,o)){armFail67.store(5);return false;}
    if(!TryAcquireSRWLockExclusive(&historyLock67))return false;
    previous67.owner=owner;previous67.slot=arm.upper;
    std::memcpy(previous67.value,o.local,sizeof o.local);
    ReleaseSRWLockExclusive(&historyLock67);
    for(int i=0;i<3;i++)put(local(slots[i]),o.local[i]);
    ++armFrames67;
    if(beat.arm>.999f&&o.error<.026f)++armTouch67;
    return true;
}

