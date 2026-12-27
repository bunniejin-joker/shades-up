#pragma once
#include "lens64.h"
#include <cmath>
#include <cstdint>
// Analytic, head-relative two-link reach. No task, outfit, physics, keyframe or root changes.
// Pure functions here run both in the existing pose pass and in offline tests.
namespace reach67 {
constexpr unsigned duration=shadePose::motionMs718, touch=645, sweep=665, settle=1010, leave=1045;
struct V { float x=0,y=0,z=0; };
struct Q { float x=0,y=0,z=0,w=1; };
inline V operator+(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline V operator-(V a,V b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline V operator*(V a,float s){return {a.x*s,a.y*s,a.z*s};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float length(V v){return std::sqrt(dot(v,v));}
inline bool unit(V& v){
    float n=length(v);if(!(n>1e-5f&&n<1e5f))return false;
    v=v*(1.f/n);return true;
}
inline float dot(Q a,Q b){return a.x*b.x+a.y*b.y+a.z*b.z+a.w*b.w;}
inline Q inverse(Q a){return {-a.x,-a.y,-a.z,a.w};}
inline Q operator*(Q a,Q b){
    return {a.w*b.x+a.x*b.w+a.y*b.z-a.z*b.y,a.w*b.y+a.y*b.w+a.z*b.x-a.x*b.z,
            a.w*b.z+a.z*b.w+a.x*b.y-a.y*b.x,a.w*b.w-a.x*b.x-a.y*b.y-a.z*b.z};
}
inline V rotate(Q a,V v){
    V q{a.x,a.y,a.z};V t=cross(q,v)*2;
    return v+t*a.w+cross(q,t);
}
inline bool norm(Q& q){
    float n=dot(q,q);
    if(!(n>.90f&&n<1.10f))return false;
    float k=1.f/std::sqrt(n);
    q={q.x*k,q.y*k,q.z*k,q.w*k};return true;
}
inline float clip(float x){return x<0.f?0.f:x>1.f?1.f:x;}
inline float smooth(float a,float b,float v){
    float f=clip((v-a)/(b-a));return f*f*(3.f-2.f*f);
}
inline Q mix(Q a,Q b,float w){
    float c=dot(a,b);if(c<0){c=-c;b={-b.x,-b.y,-b.z,-b.w};}
    float s=1-w,t=w;
    if(c<.999f){
        float theta=std::acos(c),denom=std::sin(theta);
        s=std::sin((1-w)*theta)/denom;t=std::sin(w*theta)/denom;
    }
    Q result{a.x*s+b.x*t,a.y*s+b.y*t,a.z*s+b.z*t,a.w*s+b.w*t};
    norm(result);return result;
}
inline V vec(const float* p){return {p[0],p[1],p[2]};}
inline Q rot(const float* p){return {p[0],p[1],p[2],p[3]};}
inline void put(float* p,Q q){p[0]=q.x;p[1]=q.y;p[2]=q.z;p[3]=q.w;}
inline void put(float* p,V v){p[0]=v.x;p[1]=v.y;p[2]=v.z;}
inline bool frame(V x,V guide,Q& q){
    V z=cross(x,guide);if(!unit(x)||!unit(z))return false;
    V y=cross(z,x);
    const float tr=x.x+y.y+z.z;
    if(tr>0){
        const float s=2*std::sqrt(1+tr);
        q={(y.z-z.y)/s,(z.x-x.z)/s,(x.y-y.x)/s,.25f*s};
    }else if(x.x>y.y&&x.x>z.z){
        const float s=2*std::sqrt(1+x.x-y.y-z.z);
        q={.25f*s,(x.y+y.x)/s,(x.z+z.x)/s,(y.z-z.y)/s};
    }else if(y.y>z.z){
        const float s=2*std::sqrt(1+y.y-x.x-z.z);
        q={(x.y+y.x)/s,.25f*s,(y.z+z.y)/s,(z.x-x.z)/s};
    }else{
        const float s=2*std::sqrt(1+z.z-y.y-x.x);
        q={(x.z+z.x)/s,(y.z+z.y)/s,.25f*s,(x.y-y.x)/s};
    }
    return norm(q);
}
// The pad of the left middle finger follows the local bridge midline.
// The two contact edges are estimated from the frame mount, in metres.
constexpr int contactDigit719=1;
inline V bridgePad719(bool lift){return {lift?-.0025f:.0035f,.008f,0.f};}
struct Beat { float arm=0,slide=0; bool lift=true; };
// Stop velocity AND acceleration at contact, at the top and at rest.
inline float ease718(float begin,float end,float v){
    const float t=clip((v-begin)/(end-begin));
    return clip(t*t*t*(10.f+t*(-15.f+6.f*t)));
}
// Smooth acceleration at either end with a broad middle velocity peak.
// Keep the free swing less abrupt than a quintic easing on each joint.
inline float swingTime718(float t){
    t=clip(t);
    const float a=.265f,u=t>.5f?1.f-t:t;
    const float k=u/a;
    const float area=(u<a?a*(k*k*k*(1.f-.5f*k)):u-.5f*a)/(1.f-a);
    const float t0=t>.5f?1.f-area:area;
    const float shaped=clip(.92f*t0+.08f*ease718(0,1,t));
    // The resting arm has a long lever; start flexing it early and
    // advance the shoulder more slowly until the hand clears the hip.
    return shaped-.392f*shaped*(1.f-shaped);
}
inline Beat phase(unsigned ms){
    return {swingTime718(float(ms)/touch)*swingTime718((float(duration)-float(ms))/(duration-leave)),ease718(sweep,settle,float(ms))};
}
inline shadePose::Point bridge(const shadePose::Pair63& p,float f){
    auto pt=p.low;
    put(pt.p,vec(p.low.p)*(1-f)+vec(p.high.p)*f+V{0,4.f*f*(1-f)*.011f,0});
    put(pt.q,mix(rot(p.low.q),rot(p.high.q),f));return pt;
}
inline bool acceptable(const shadePose::Pair63& p,shadePose::Point x){
    shadePose::Pair63 path;
    if(!shadePose::motionPath(p,path)||!shadePose::inRange(x)||!shadePose::unit(x.q))return false;
    // Restrict the motion to the measured arc, including the default hair offset.
    V axis=vec(p.high.p)-vec(p.low.p),delta=vec(x.p)-vec(p.low.p);
    float f=dot(delta,axis)/dot(axis,axis);
    if(!(f>=-.18f&&f<=1.18f))return false;
    auto at=bridge(path,clip(f));
    return shadePose::millimetres(x,at)<27.f&&shadePose::degrees(x,at)<15.f;
}
// Reuse the gesture corridor in either direction. This can also correct
// a high-to-high drift when the game already reports "raised".
inline bool apply68(const shadePose::Pair63& p,const shadePose::Point& x){
    if(shadePose::at68(x,p.high))return false;
    const int to=shadePose::displayKind(p.high);
    const auto nose=shadePose::baseFor(to?to:shadePose::displayKind(p.low)).low;
    // Steady-state destinations must be a chosen grid point or the nose,
    // even if a malformed target would shift the arc over a valid input.
    const auto& low=to?p.low:p.high;
    if(!shadePose::validMotion(p)||!(shadePose::millimetres(low,nose)<9.f&&shadePose::degrees(low,nose)<8.f))return false;
    if(acceptable(p,x))return true;
    // Only the static path reaches this point. A previously raised mount can
    // be outside the next setting's nose-to-hair arc. Re-seat it only if BOTH
    // high positions match verified production grids and a common safe nose.
    // The active arm path continues to use acceptable() without any exception.
    const int from=shadePose::displayKind(x);
    if(!to||!from)return false;
    return shadePose::validMotion({p.low,x});
}
struct Node { Q q; V p; };
// R7.17. Measurements and corrections use the current hand's frame, never a
// fixed model size, bone index, or absolute pose. Distances are in metres.
inline bool swing717(V source,V target,Q& q){
    if(!unit(source)||!unit(target))return false;
    float c=dot(source,target);
    if(!(c>-.9985f))return false;
    V v=cross(source,target);
    const float r=std::sqrt(2*(1+c));
    q={v.x/r,v.y/r,v.z/r,.5f*r};
    return norm(q);
}
inline float clamp717(float v,float amp){return std::max(-amp,std::min(amp,v));}
inline Q limit717(Q q,float radians){
    float t=std::acos(clip(std::abs(q.w)))*2;
    return t>radians?mix({},q,radians/t):q;
}
inline Q roll717(Q q,V axis,float amount,float limit){
    if(!norm(q)||!unit(axis))return {};
    const float p=dot({q.x,q.y,q.z},axis);
    if(q.w*q.w+p*p<1.e-6f)return {};
    float a=std::atan2(q.w<0?-p:p,std::abs(q.w));
    float half=.5f*clamp717(2*a*amount,limit);
    V vecPart=axis*std::sin(half);
    return {vecPart.x,vecPart.y,vecPart.z,std::cos(half)};
}
struct Palm717 { V forward,radial,pad; };
inline bool palm717(V index,V pinky,Palm717& palm){
    V axis=(index+pinky)*.5f,radial=index-pinky;
    if(!(length(axis)>.042f&&length(axis)<.144f&&length(radial)>.022f&&length(radial)<.132f&&
         length(cross(axis,radial))>.0014f&&unit(axis)))return false;
    radial=radial-axis*dot(axis,radial);
    if(!unit(radial))return false;
    // Left hand, right-handed coordinates. With the hand flat on a table
    // the fingers point forward (+Y), the thumb right (+X), the palm DOWN (-Z).
    palm={axis,radial,cross(axis,radial)};
    return true;
}
struct Digit717 { Node joint[3]{}; Q local[3]{}; };
struct Curl717 { Q local[3]{}; V pad,normal; };
inline bool curl717(const Palm717& palm,Digit717 d,int digit,float weight,Curl717& out){
    if(!(digit>=0&&digit<4&&weight>=0&&weight<=1))return false;
    for(int j=0;j<3;++j){
        if(!norm(d.joint[j].q)||!norm(d.local[j]))return false;
        if(j&&std::abs(dot(d.joint[j-1].q*d.local[j],d.joint[j].q))<.996f)return false;
    }
    const V a=d.joint[0].p,b=d.joint[1].p,c=d.joint[2].p;
    const float l1=length(b-a),l2=length(c-b);
    if(!(l1>.016f&&l1<.067f&&l2>.009f&&l2<.048f&&length(a)>.035f&&length(a)<.152f))return false;
    V end=rotate(d.joint[2].q,{1,0,0});
    if(!(dot(end,c-b)>-.001f))return false;
    const float distal=std::max(.014f,std::min(.0255f,l2*.85f));
    V bones[3]={b-a,c-b,end*distal};
    // MCP, PIP and DIP targets, expressed as cumulative flexion in the palm plane.
    // Lead with the middle pad. Keep the adjacent knuckles back and bend
    // the distal joints so the resting fingers stay in front of the lenses.
    constexpr float bend[4][3]={{-.16f,.77f,1.34f},{.36f,.52f,.67f},{-.10f,.67f,1.08f},{-.045f,.68f,1.02f}};
    constexpr float spread[4]={.033f,.001f,-.022f,-.052f};
    constexpr float maxTurn[3]={.98f,1.19f,.84f};
    V straight=palm.forward+palm.radial*spread[digit];
    if(!unit(straight))return false;
    V tip=a;Q carry{};
    for(int j=0;j<3;++j){
        const float angle=bend[digit][j];
        const V want=straight*std::cos(angle)+palm.pad*std::sin(angle);
        Q delta;
        if(!swing717(rotate(carry,bones[j]),want,delta))return false;
        delta=mix({},limit717(delta,maxTurn[j]),weight);
        const Q parent=carry*d.joint[j].q*inverse(d.local[j]);
        out.local[j]=inverse(parent)*delta*parent*d.local[j];
        carry=delta*carry;
        if(!norm(out.local[j])||!norm(carry))return false;
        tip=tip+rotate(carry,bones[j]);
    }
    V finalDir=rotate(carry,end);
    out.normal=cross(finalDir,palm.radial);
    if(!unit(out.normal))return false;
    out.pad=tip+out.normal*.0032f;
    return length(out.pad)<.255f;
}

struct Input {
    Node upper,fore,hand,head,mountParent;
    Q local[3]{};
    V tipLocal{.18f,.010f,.020f},acrossLocal{0,1,0};
    // axis of the actual left side of the head
    float lateral=1; V shoulderLine{},padLocal{},volar{};
};
struct Output {
    Q local[3]{};
    V tip,goal,elbow,wrist;
    float error=0, padFacing=0;
};
inline bool solve(Input in,const shadePose::Point& mount,Beat b,Output& o){
    if(!(b.arm>=0&&b.arm<=1&&b.slide>=0&&b.slide<=1&&std::abs(in.lateral)==1))return false;
    if(!norm(in.upper.q)||!norm(in.fore.q)||!norm(in.hand.q)||!norm(in.head.q)||!norm(in.mountParent.q))return false;
    for(auto& q:in.local)if(!norm(q))return false;
    const V a=in.upper.p, elbow=in.fore.p, hand=in.hand.p;
    const float l1=length(elbow-a),l2=length(hand-elbow);
    if(!(l1>.19f&&l1<.445f&&l2>.165f&&l2<.40f&&length(in.head.p-a)<.59f))return false;
    const V up=rotate(in.head.q,{1,0,0}),front=rotate(in.head.q,{0,1,0}),side=rotate(in.head.q,{0,0,in.lateral});
    V bridgeAt=in.mountParent.p+rotate(in.mountParent.q,vec(mount.p));
    if(!(length(bridgeAt-in.head.p)<.285f))return false;

    // Select the lower lip when lifting and the upper lip when lowering.
    // The target rides the measured mount, including the player's hair fit.
    const float seated=clip(b.arm);
    Q lens=in.mountParent.q*rot(mount.q);
    if(!norm(lens))return false;
    // Once seated, keep lateral offset at zero, including during head turns.
    const float height=b.lift?b.slide:1.f-b.slide;
    const V goal=bridgeAt+rotate(lens,bridgePad719(b.lift))
        +(front*.072f+side*.020f)*(1.f-seated);
    // The forearm approaches from outside the cheek. During release the
    // fingertip clears the frame before the arm returns to its native pose.
    V approach=up*(.90f-.10f*height)-front*(.67f+.13f*height)-side*.38f;
    if(!unit(approach))return false;
    const float span=length(in.tipLocal);
    if(!(span>.075f&&span<.245f))return false;
    // Admit more reach in front of the face for broad shoulders and
    // long arms. Cap flexion by changing the direction, not bone lengths.
    V line=goal-a;
    const float distance=length(line);
    const float minD2=l1*l1+l2*l2-1.6383f*l1*l2; // cos(145 degrees) x 2
    if(!unit(line))return false;
    float cap=(distance*distance+span*span-minD2)/(2*distance*span);
    float cosine=dot(approach,line);
    if(cosine>cap){
        V tangent=approach-line*cosine;
        if(cap<-.96f||!unit(tangent))return false;
        approach=line*cap+tangent*std::sqrt(std::max(0.f,1-cap*cap));
    }
    V wrist=goal-approach*span;
    V dir=wrist-a;
    float d=length(dir);
    if(!(d>std::abs(l1-l2)+.04f&&d<(l1+l2)+.07f)||!unit(dir))return false;
    d=std::min(d,(l1+l2)*.987f);
    // Blend the head frame with the shoulder line so turning the head does
    // not pivot the entire upper arm. Keep the elbow away from the ribs.
    V outSide=in.shoulderLine;
    if(!unit(outSide))outSide=side;
    V straightAhead=cross(outSide,up);
    if(!unit(straightAhead)||dot(straightAhead,front)<0)straightAhead=front;
    V pole=up*(-1.f)+outSide*.39f+front*.23f+straightAhead*.22f+side*.10f;
    pole=pole-dir*dot(pole,dir);
    if(!unit(pole))return false;
    float along=(l1*l1-l2*l2+d*d)/(2*d);
    float side2=l1*l1-along*along;
    if(!(side2>0))return false;
    V first=dir*along+pole*std::sqrt(side2), second=dir*d-first;
    Q upper,fore,handAxes,tipAxes;
    V padGuide=front*(-1.f+.10f*height)-side*.12f-up*(.12f+.07f*height);
    V localPad=in.padLocal;
    if(!unit(localPad)){
        localPad=cross(in.tipLocal,in.acrossLocal);
        if(!unit(localPad))return false;
    }
    if(!frame(first,second,upper)||!frame(second,first*(-1),fore)||
       !frame(approach,padGuide,handAxes)||!frame(in.tipLocal,localPad,tipAxes))return false;
    Q desiredHand=handAxes*inverse(tipAxes);
    // Transport the existing flexion plane. Keep the elbow a hinge even
    // for rigs whose local Y axes do not line up with the bend direction.
    V restFirst=elbow-a,restSecond=hand-elbow;
    if(!unit(restFirst)||!unit(restSecond))return false;
    // A walking hand can pass behind the hip and the elbow can cross
    // straight. Never blend two opposite normals or switch sides there.
    V torso=cross(outSide,up);
    if(!unit(torso))torso=front;
    if(dot(torso,front)<0)torso=torso*(-1.f);
    V guide=torso-restFirst*dot(restFirst,torso);
    if(!unit(guide)){
        guide=up-restFirst*dot(restFirst,up);
        if(!unit(guide))return false;
    }
    const V outside=cross(restFirst,guide);
    const float projected=dot(restSecond,guide);
    const float support=smooth(.02f,.31f,projected);
    const V hinge=guide*std::max(.18f,projected)+outside*(dot(restSecond,outside)*support);
    Q restU,restF;
    if(!frame(restFirst,hinge,restU)||
       !frame(restSecond,cross(cross(restFirst,hinge),restSecond),restF))return false;
    upper=upper*inverse(restU)*in.upper.q;
    fore=fore*inverse(restF)*in.fore.q;
    // Share the palm rotation with the forearm as the finger meets the bridge.
    V forward=cross(in.acrossLocal,in.volar);
    if(!unit(forward))forward=in.tipLocal;
    Q palmBasis,neutral;
    if(!frame(forward,in.acrossLocal,palmBasis)||!frame(second,first*(-1),neutral))return false;
    Q turn=desiredHand*palmBasis*inverse(neutral);
    if(!norm(turn))return false;
    fore=roll717(turn,second,.84f,1.37f)*fore;
    const Q base=in.upper.q*inverse(in.local[0]);
    Q target[3]={inverse(base)*upper,inverse(upper)*fore,inverse(fore)*desiredHand};
    for(int i=0;i<3;++i){
        if(!norm(target[i]))return false;
        // Lift through the elbow before settling the wrist. Keep the
        // shoulder quiet until the forearm has cleared the resting pose.
        const float lag=i==0?-.19f:i==1?.28f:-.38f;
        const float w=clip(b.arm+lag*b.arm*(1-b.arm));
        o.local[i]=mix(in.local[i],target[i],w);
        if(!norm(o.local[i]))return false;
    }
    o.goal=goal;
    Q u=base*o.local[0],f=u*o.local[1],h=f*o.local[2];
    o.elbow=a+rotate(u*inverse(in.upper.q),elbow-a);
    o.wrist=o.elbow+rotate(f*inverse(in.fore.q),hand-elbow);
    o.tip=o.wrist+rotate(h,in.tipLocal);
    V inward=in.head.p-goal,volar=in.volar;
    if(!unit(inward))return false;
    if(!unit(volar))volar=localPad;
    o.padFacing=dot(rotate(h,volar),inward);
    o.error=length(o.tip-goal);
    return std::isfinite(o.error)&&std::isfinite(o.padFacing)&&(b.arm<.9999f||o.error<.012f);
}
} // namespace reach67
