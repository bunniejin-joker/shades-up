#pragma once
#include "lens64.h"
#include <cmath>
#include <cstdint>
// Analytic, head-relative two-link reach. No task, outfit, physics, keyframe or root changes.
// Pure functions here run both in the existing pose pass and in offline tests.
namespace reach67 {
constexpr unsigned duration=1550, touch=530, sweep=570, settle=870, leave=945;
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
struct Beat { float arm=0,slide=0; };
inline Beat phase(unsigned ms){
    return {smooth(0,touch,float(ms))*(1-smooth(leave,duration,float(ms))),smooth(sweep,settle,float(ms))};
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
struct Input {
    Node upper,fore,hand,head,mountParent;
    Q local[3]{};
    V tipLocal{.163f,.022f,0},acrossLocal{0,1,0};
    // axis of the actual left side of the head
    float lateral=1;
};
struct Output {
    Q local[3]{};
    V tip,goal,elbow,wrist;
    float error=0;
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
    // Aim the index at the outer edge of the left lens, leaving room in front on the way in/out.
    const V goal=bridgeAt+side*.055f+front*(.013f+.067f*(1-b.arm));
    V approach=up*.82f-front*.53f-side*.34f;
    if(!unit(approach))return false;
    const float span=length(in.tipLocal);
    if(!(span>.075f&&span<.245f))return false;
    V wrist=goal-approach*span;
    V dir=wrist-a;
    float d=length(dir);
    if(!(d>std::abs(l1-l2)+.04f&&d<(l1+l2)+.07f)||!unit(dir))return false;
    d=std::min(d,(l1+l2)*.987f);
    // Elbow goes below and slightly outside the cheek, with a stable bend plane.
    V pole=up*(-1.f)+side*.49f+front*.22f;
    pole=pole-dir*dot(pole,dir);
    if(!unit(pole))return false;
    float along=(l1*l1-l2*l2+d*d)/(2*d);
    float side2=l1*l1-along*along;
    if(!(side2>0))return false;
    V first=dir*along+pole*std::sqrt(side2), second=dir*d-first;
    Q upper,fore,handAxes,tipAxes;
    if(!frame(first,second,upper)||!frame(second,first*(-1),fore)||
       !frame(approach,side*(-1),handAxes)||!frame(in.tipLocal,in.acrossLocal,tipAxes))return false;
    const Q desiredHand=handAxes*inverse(tipAxes);
    // Preserve any existing small bind-axis corrections in the arm.
    Q upperAxis,foreAxis;
    if(!frame(rotate(inverse(in.upper.q),elbow-a),{0,1,0},upperAxis)||
       !frame(rotate(inverse(in.fore.q),hand-elbow),{0,1,0},foreAxis))return false;
    upper=upper*inverse(upperAxis);fore=fore*inverse(foreAxis);
    const Q base=in.upper.q*inverse(in.local[0]);
    Q target[3]={inverse(base)*upper,inverse(upper)*fore,inverse(fore)*desiredHand};
    for(int i=0;i<3;++i){
        if(!norm(target[i]))return false;
        o.local[i]=mix(in.local[i],target[i],b.arm);
        if(!norm(o.local[i]))return false;
    }
    o.goal=goal;
    Q u=base*o.local[0],f=u*o.local[1],h=f*o.local[2];
    o.elbow=a+rotate(u*inverse(in.upper.q),elbow-a);
    o.wrist=o.elbow+rotate(f*inverse(in.fore.q),hand-elbow);
    o.tip=o.wrist+rotate(h,in.tipLocal);
    o.error=length(o.tip-goal);
    return std::isfinite(o.error)&&(b.arm<.9999f||o.error<.058f);
}
} // namespace reach67
