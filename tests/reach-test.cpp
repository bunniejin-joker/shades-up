#include "source/src/reach67.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#undef assert
#define assert(x) do{ if(!(x)){std::printf("FAIL line %d: %s\n",__LINE__,#x);std::exit(2);} }while(false)
using namespace reach67;
static Input trial(float size,float tilt,float yaw){
    Input i;
    V top{-.192f,-.012f,.184f}, first{-1,-.10f,.085f},second{-.85f,.39f,-.04f};
    unit(first);unit(second);
    i.upper.p=top*size;
    i.fore.p=i.upper.p+first*(size*.299f);
    i.hand.p=i.fore.p+second*(size*.265f);
    assert(frame(first,second,i.upper.q)&&frame(second,first*(-1),i.fore.q));
    i.hand.q=i.fore.q;
    i.local[0]=i.upper.q;i.local[1]=inverse(i.upper.q)*i.fore.q;i.local[2]={};
    Q q1{0,0,std::sin(tilt*.5f),std::cos(tilt*.5f)},q2{std::sin(yaw*.5f),0,0,std::cos(yaw*.5f)};
    i.head.q=q1*q2;
    i.mountParent.q=i.head.q;
    i.mountParent.p=rotate(i.head.q,{.0544f,.1014f,-.0007f});
    return i;
}
int main(){
    using namespace shadePose;
    int frames=0,touches=0;float maxErr=0,minFace=10,minBody=10,maxStep=0;
    constexpr int h=Offset::maxUp-Offset::minUp+1,w=Offset::maxFront-Offset::minFront+1;
    constexpr int grids=4;
    auto point=[=](int n){
        return anchor(n/(h*w)+1,{n/w%h+Offset::minUp,n%w+Offset::minFront});
    };
    // Validate every tilted position (including +/- quaternion encoding),
    // and the opposite angular extremes on all pairs of grid positions.
    for(int a=0;a<grids*h*w;++a){
        const int kind=a/(h*w)+1;
        auto p=baseFor(kind);
        for(int n=-24;n<=24;n++){
            if(n%2&&std::abs(n)>6)continue;
            p.high=anchor(kind,{a/w%h+Offset::minUp,a%w+Offset::minFront,n});
            assert(validMotion(p)&&displayKind(p.high)==kind);
            // Test an intentionally invalid rotation just beyond the display range.
            if(n==24||n==-24){
                auto wrong=p.high;
                const float r=(n>0?1.f:-1.f)*tiltStep*2.f;
                float extra[4]={0,0,std::sin(r),std::cos(r)};
                multiply64(extra,p.high.q,wrong.q);unit(wrong.q);
                assert(!isDisplay(wrong));
                auto foreign=p;foreign.high=wrong;
                assert(!validMotion(foreign)&&!apply68(foreign,p.high));
            }
            auto neg=p.high;for(auto& q:neg.q)q=-q;
            assert(displayKind(neg)==kind);
            assert(millimetres(p.high,point(a))<.0001f);
            assert(std::abs(degrees(p.high,point(a))-std::abs(n*.5f))<.08f);
            Rig64 rig;rig.raised=rig.matched=true;Pair63 restored;
            assert(plan64(rig,p.high,restored,baseFor(a/(h*w)+1))&&at68(restored.low,p.low));
            for(bool up:{true,false}){
                auto aim=aim64(p,up);
                for(unsigned k=0;k<=64;k++)assert(acceptable(aim,bridge(aim,k/64.f)));
                assert(apply68(aim,aim.low)&&!apply68(aim,aim.high));
            }
        }
    }
    int reseated=0;
    for(int a=0;a<grids*h*w;++a)for(int sign:{-1,1}){
        auto p=baseFor(a/(h*w)+1);
        p.high=anchor(a/(h*w)+1,{a/w%h+Offset::minUp,a%w+Offset::minFront,sign*24});
        for(int b=0;b<grids*h*w;++b){
            auto previous=anchor(b/(h*w)+1,{b/w%h+Offset::minUp,b%w+Offset::minFront,-sign*24});
            if(!apply68(p,previous)){
                std::printf("FAIL static tilt move from=%d to=%d sign=%d\n",b,a,sign);
                return 5;
            }
        }
    }
    printf("PASS %d preset positions including legacy tilts, %d opposite limit moves, all motion arcs.\n",grids*h*w*31,2*grids*grids*h*w*h*w);
    for(int a=0;a<grids*h*w;++a){
        auto p=baseFor(a/(h*w)+1);p.high=point(a);assert(validPair(p)&&isDisplay(p.high));
        Rig64 rig;rig.raised=rig.matched=true;
        Pair63 restored;assert(plan64(rig,p.high,restored,baseFor(a/(h*w)+1))&&at68(restored.low,p.low));
        for(int b=0;b<grids*h*w;++b){
            const auto previous=point(b);
            // Only a static, already-raised mount may be re-seated. The
            // reverse hand motion begins at the verified previous position.
            assert(apply68(p,previous)==!at68(previous,p.high));
            assert(acceptable({previous,p.low},previous));
            if(!acceptable(p,previous)){
                ++reseated;
                assert(displayKind(previous)!=displayKind(p.high));
                auto bad=previous;bad.p[2]+=.004f;
                // A shifted source can project INSIDE the ordinary native
                // arc. It must never receive the separate cross-grid exception.
                assert(!isDisplay(bad)&&apply68(p,bad)==acceptable(p,bad));
                bad=previous;bad.p[2]-=.004f;
                // A lateral shift of either sign can enter the native arc near
                // the 1.18 projection limit on a shorter Lucia trajectory.
                // Keep the legacy check and reject any out-of-arc exception.
                if(displayKind(previous)<=2&&displayKind(p.high)<=2)
                    assert(!isDisplay(bad)&&!acceptable(p,bad)&&!apply68(p,bad));
                assert(!isDisplay(bad)&&apply68(p,bad)==acceptable(p,bad));
                bad=previous;bad.p[2]-=.035f;
                assert(!isDisplay(bad)&&!acceptable(p,bad)&&!apply68(p,bad));
                bad=previous;bad.q[0]=NAN;assert(!apply68(p,bad));
                auto missing=p;missing.low.p[0]=-.025f;
                assert(!apply68(missing,previous));
                auto off=p;off.high.p[2]-=.003f;
                assert(!apply68(off,previous));
            }
        }
        auto far=p.high;far.p[0]+=.08f;assert(!plan64(rig,far,restored));
    }
    assert(reseated>0);
    printf("PASS %d verified static cross-profile moves outside the gesture arc.\n",reseated);
    printf("PASS %d grid positions, %d transitions, both directions.\n",grids*h*w,grids*grids*h*w*h*w);
    for(int hair=0;hair<grids*h*w;hair++)for(bool up:{true,false})
      for(float size:{.90f,1.f,1.10f})for(float tilt:{-.21f,0.f,.25f})for(float yaw:{-.48f,0.f,.48f}){
        auto p=baseFor(hair/(h*w)+1);p.high=point(hair);
        assert(validPair(p));
        const auto native=baseFor(hair/(h*w)+1);
        Pair63 aim=aim64(p,up);
        assert(apply68(aim,up?native.low:native.high));
        assert(!apply68(aim,aim.high));
        auto projected=p.high;
        projected.p[0]+=.0544f;projected.p[1]+=.1014f;projected.p[2]-=.0007f;
        assert(endpoint64(projected)==1);
        auto foreign=aim.low; foreign.p[2]+=.061f;
        assert(!apply68(aim,foreign));
        p=aim;
        Input i=trial(size,tilt,yaw);
        V last{};
        for(unsigned t=0;t<=duration;t+=5){
            Beat b=phase(t);b.lift=up;Output o;
            auto m=bridge(p,b.slide);
            assert(acceptable(p,m));
            if(!solve(i,m,b,o)){printf("reject hair=%d up=%d size=%f tilt=%f yaw=%f ms=%u\n",hair,int(up),size,tilt,yaw,t);return 2;}
            if(t<=sweep)assert(millimetres(p.low,m)<.001f);
            if(t>=settle)assert(millimetres(p.high,m)<.001f);
            assert(std::abs(length(o.elbow-i.upper.p)-length(i.fore.p-i.upper.p))<.0001f);
            assert(std::abs(length(o.wrist-o.elbow)-length(i.hand.p-i.fore.p))<.0001f);
            if(t>=touch&&t<=leave){maxErr=std::max(maxErr,o.error);++touches;}
            if(t==0||t==duration)assert(length(o.wrist-i.hand.p)<.0001f&&length(o.elbow-i.fore.p)<.0001f);
            if(t)maxStep=std::max(maxStep,length(o.wrist-last));
            minFace=std::min(minFace,length(o.wrist));
            if(o.wrist.x<-.17f)minBody=std::min(minBody,length({0,o.wrist.y,o.wrist.z}));
            last=o.wrist;
            ++frames;
        }
    }
    auto p=reference64(); auto i=trial(1,0,0); Output o;
    auto invalid=i;invalid.upper.q.x=NAN;assert(!solve(invalid,p.low,{1,1},o));
    invalid=i;invalid.hand.p=invalid.fore.p;assert(!solve(invalid,p.low,{1,1},o));
    invalid=i;invalid.local[2].w=0;assert(!solve(invalid,p.low,{1,1},o));
    invalid=i;invalid.mountParent.p.y=1;assert(!solve(invalid,p.low,{1,1},o));
    invalid=i;invalid.tipLocal={};assert(!solve(invalid,p.low,{1,1},o));
    auto wrong=p.low;wrong.p[2]+=.09f;assert(!acceptable(p,wrong));
    printf("frames=%d contact=%d maxTipError=%.3fmm wristClearanceFace=%.1fmm Body=%.1fmm maxWristStep5ms=%.1fmm\n",
        frames,touches,maxErr*1000,minFace*1000,minBody*1000,maxStep*1000);
    if(maxStep>.037f||minFace<.109f||minBody<.125f||maxErr>.003f)return 3;
    puts("PASS: head turns, scale, both directions, all adjustment positions, lengths, final return, invalid inputs. Synthetic only.");
}
