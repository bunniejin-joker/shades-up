#pragma once
#include "r62_pose.h"
namespace shadePose {
constexpr unsigned int kJasonRound=0x5EEF21E2u;
struct Pair63 {Point low,high;};
inline bool inRange(Point v){
    if(!unit(v.q))return false;
    for(float f:v.p)if(!(std::abs(f)<.42f))return false;
    return true;
}
inline bool validPair(const Pair63& c){
    if(!inRange(c.low)||!inRange(c.high))return false;
    const float a=degrees(c.low,c.high),m=millimetres(c.low,c.high);
    return a>=36&&a<=50&&m>=104&&m<=142;
}
inline bool isRoot(const Move& h){
    return h.down.bone==290&&h.down.parent==289&&h.down.slot==290&&
        std::fabs(h.down.p[0]-.0549f)<.022f&&std::fabs(h.down.p[1]-.1043f)<.022f&&
        std::fabs(h.up.p[0]-.1705f)<.022f&&std::fabs(h.up.p[1]-.0615f)<.022f&&
        std::fabs(h.down.p[2])<.018f&&std::fabs(h.up.p[2])<.018f&&
        h.angle>=36&&h.angle<=50&&h.mm>=104&&h.mm<=142;
}
inline bool coherent(const std::vector<Move>& a){
    bool root=false,l=false,r=false;
    for(auto& h:a){
        if(isRoot(h))root=true;
        if(h.down.parent!=290||h.angle<34||h.angle>52)continue;
        l|=h.down.p[2]>.042f&&h.up.p[2]>.042f;
        r|=h.down.p[2]<-.042f&&h.up.p[2]<-.042f;
    }
    return root&&l&&r;
}
inline bool sameLocal(const Point& a,const Point& b){
    return inRange(a)&&inRange(b)&&millimetres(a,b)<4&&degrees(a,b)<4;
}
// Project only from an observed lowered position. Never integrate or modify scaling.
inline bool needsLift(const Pair63& c,const Point& current){
    return inRange(current)&&millimetres(current,c.low)<14&&degrees(current,c.low)<10;
}
void release();
unsigned long changes();
unsigned long calls();
}
