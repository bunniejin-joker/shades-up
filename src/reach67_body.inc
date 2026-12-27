// Same guarded bodyshape pose pass. Bind by names on the UI thread only.
struct Arm67 {
    int upper=-1,fore=-1,hand=-1,head=-1,bridgeParent=-1,right=-1;
    int digit[4][3]={{-1,-1,-1},{-1,-1,-1},{-1,-1,-1},{-1,-1,-1}},roll[3]={-1,-1,-1};
    bool ok=false;
};
std::atomic<unsigned long> armFrames67{0},armTouch67{0},armBlocked67{0},armFallback67{0};
std::atomic<int> armFail67{0};
std::atomic<unsigned long> middleFrames719{0},wristFrames717{0};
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
    // Only the real middle chain can drive a reach. The outside knuckles
    // define the palm plane, even if the rest of their chain is unavailable.
    if(out.digit[reach67::contactDigit719][2]<0||out.digit[0][0]<0||out.digit[3][0]<0){
        armFail67.store(8);return {};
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
        // Give the contact finger a slight lead. Its neighbours stay relaxed.
        const float delay=i==contactDigit719?.045f:(i==0?.090f:.068f+.018f*i);
        const float grip=smooth(delay,.96f,beat.arm);
        use[i]=curl717(palm,d,i,grip,fingers[i]);
        if(i==contactDigit719&&use[i]){
            Curl717 seated;
            if(!curl717(palm,d,i,1.f,seated))return false;
            in.tipLocal=seated.pad;
            in.padLocal=seated.normal;
        }
    }
    // Never substitute a different fingertip or a guessed point on a sparse rig.
    if(!use[contactDigit719]||!(length(in.tipLocal)>.075f)){
        ++armFallback67;armFail67.store(8);return false;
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
    ++middleFrames719;
    ++armFrames67;
    if(beat.arm>.999f&&o.error<.012f&&o.padFacing>=.35f)++armTouch67;
    return true;
}
