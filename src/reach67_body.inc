// Same guarded bodyshape pose pass. Bind by names on the UI thread only.
struct Arm67 {
    int upper=-1,fore=-1,hand=-1,head=-1,bridgeParent=-1,right=-1,fallbackEnd=-1;
    int digit[4][3]={{-1,-1,-1},{-1,-1,-1},{-1,-1,-1},{-1,-1,-1}},roll[3]={-1,-1,-1};
    bool ok=false;
};
std::atomic<unsigned long> armFrames67{0},armTouch67{0},armBlocked67{0},armFallback67{0};
std::atomic<int> armFail67{0};
std::atomic<unsigned long> indexFrames717{0},wristFrames717{0};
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
    out.fallbackEnd=finger("skel_l_finger13");
    // A finger is accepted only as a complete MCP -> PIP -> DIP chain on
    // this exact hand. Never infer adjacent slots from the first slot.
    const char* digits[4][3]={
        {"skel_l_finger11","skel_l_finger12","skel_l_finger13"},
        {"skel_l_finger21","skel_l_finger22","skel_l_finger23"},
        {"skel_l_finger31","skel_l_finger32","skel_l_finger33"},
        {"skel_l_finger41","skel_l_finger42","skel_l_finger43"}};
    int used[22]{};int countUsed=0;
    for(int x:wanted)used[countUsed++]=x;
    auto addUnique=[&](int s){
        if(s<0||s>=sk.n||countUsed>=22)return false;
        for(int j=0;j<countUsed;++j)if(s==used[j])return false;
        used[countUsed++]=s;
        return true;
    };
    for(int i=0;i<4;++i){
        int last=-1;
        for(int j=0;j<3;++j){
            int bone=boneIndex(sk.obj,digits[i][j]);
            if(bone<0||bone>=int(sk.count)||(j&&parentOf(sk,bone)!=last))break;
            if(!j){
                int root=bone;
                for(int k=0;k<4&&root>=0&&root<int(sk.count)&&root!=hand;++k)root=parentOf(sk,root);
                if(root!=hand)break;
            }
            int s=slotOf(sk,bone);
            if(!addUnique(s))break;
            out.digit[i][j]=s;last=bone;
        }
    }
    // Only verified roll helpers directly attached to the forearm can
    // receive twist. Child roll chains already follow their own parent.
    const char* rolls[]={"rb_l_wrist01","rb_l_wrist02","rb_l_wrist03"};
    for(int j=0;j<3;++j){
        int bone=boneIndex(sk.obj,rolls[j]);
        if(bone<0||bone>=int(sk.count)||parentOf(sk,bone)!=fore)continue;
        int s=slotOf(sk,bone);if(addUnique(s))out.roll[j]=s;
    }
    out.ok=true;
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
    in.shoulderLine=sideLine;
    if(!norm(in.hand.q)||!norm(in.fore.q)){armFail67.store(6);return false;}
    const Q toHand=inverse(in.hand.q);
    auto at=[&](int slot){return rotate(toHand,node(slot).p-in.hand.p);};
    const int index=arm.digit[0][0],little=arm.digit[3][0];
    Palm717 palm;
    if(index<0||little<0||!palm717(at(index),at(little),palm)){
        // Unknown LOD or busy hand: allow the lens toggle but never aim an
        // invented hand at the actor's eye.
        armFail67.store(7);return false;
    }
    in.acrossLocal=palm.radial;in.padLocal=palm.pad;in.volar=palm.pad;
    Curl717 fingers[4]{};bool use[4]{};
    for(int i=0;i<4;++i){
        if(arm.digit[i][2]<0)continue;
        Digit717 d;
        for(int j=0;j<3;++j){
            const int s=arm.digit[i][j];
            d.joint[j]={toHand*node(s).q,at(s)};
            d.local[j]=rot(local(s));
        }
        const float grip=smooth(.06f+.029f*i,.96f,beat.arm);
        use[i]=curl717(palm,d,i,grip,fingers[i]);
        if(i==0&&use[i]){
            Curl717 seated;
            if(!curl717(palm,d,i,1.f,seated))return false;
            in.tipLocal=seated.pad;
            in.padLocal=seated.normal;
        }
    }
    if(use[0]){
        // The IK target is the contact pose. The actual finger opens as
        // the arm rises, independently of the approach interpolation.
        if(!(length(in.tipLocal)>.075f))return false;
    }else{
        // Coarser skeletons can omit the middle joint. Still require the
        // real end bone and a forward index before allowing the hand.
        ++armFallback67;
        if(arm.fallbackEnd<0){armFail67.store(8);return false;}
        auto end=node(arm.fallbackEnd);
        if(!norm(end.q)){armFail67.store(8);return false;}
        in.tipLocal=at(arm.fallbackEnd)+rotate(toHand*end.q,{.020f,0,0})+palm.pad*.003f;
        if(!(dot(in.tipLocal-at(index),palm.forward)>.021f&&length(in.tipLocal)<.235f)){
            armFail67.store(8);return false;
        }
        for(int i=1;i<4;++i)use[i]=false;
    }
    Output o;
    if(!solve(in,mount,beat,o)){armFail67.store(5);return false;}
    if(beat.arm>.999f&&o.padFacing<.35f){armFail67.store(9);return false;}
    // The roll helper weights follow their distance along the real forearm.
    // No skin, garment, scale, muscle, wrist-volume or translation writes.
    Q rolls[3]{};bool useRoll[3]{};
    V axis=rotate(inverse(in.fore.q),in.hand.p-in.fore.p);
    const float foreLen=length(axis);
    if(unit(axis)){
        const Q twist=o.local[2]*inverse(in.local[2]);
        for(int j=0;j<3;++j){
            const int r=arm.roll[j];if(r<0)continue;
            V v=rotate(inverse(in.fore.q),node(r).p-in.fore.p);
            const float offset=dot(axis,v),frac=offset/foreLen;
            if(!(frac>.28f&&frac<1.06f&&length(v-axis*offset)<.052f))continue;
            Q native=rot(local(r));
            if(!norm(native))continue;
            rolls[j]=roll717(twist,axis,.57f*smooth(.27f,1.f,frac),.28f)*native;
            useRoll[j]=norm(rolls[j]);
        }
    }
    if(!TryAcquireSRWLockExclusive(&historyLock67))return false;
    previous67.owner=owner;previous67.slot=arm.upper;
    std::memcpy(previous67.value,o.local,sizeof o.local);
    ReleaseSRWLockExclusive(&historyLock67);
    for(int i=0;i<3;i++)put(local(slots[i]),o.local[i]);
    for(int i=0;i<4;++i)if(use[i])for(int j=0;j<3;++j)put(local(arm.digit[i][j]),fingers[i].local[j]);
    bool rolled=false;
    for(int j=0;j<3;++j)if(useRoll[j]){put(local(arm.roll[j]),rolls[j]);rolled=true;}
    if(rolled)++wristFrames717;
    if(use[0])++indexFrames717;
    ++armFrames67;
    if(beat.arm>.999f&&o.error<.012f&&o.padFacing>=.35f)++armTouch67;
    return true;
}
