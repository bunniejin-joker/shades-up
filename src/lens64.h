#pragma once
#include "pose63.h"
#include <cstdint>
namespace shadePose {
constexpr unsigned motionMs718=1700;

struct Rig64{
    int root=-1,slot=-1,parent=-1,base=0,total=0,head=-1;
    bool raised=false,matched=false;
    uint64_t start67=0;
    bool inScene78=false; // select a distinct continuous pause for a story scene
    int selectedLead=-1;
    uint32_t selectedItem=0;
    uintptr_t selectedDef=0;
    bool photoReady=false; // static, verified choice; never set during a gesture
};
// Local transforms measured on the game's own eyewear mount in build 1.0.2.1.
inline Pair63 reference64(){
    Pair63 r{
        {-1,-1,-1,{.000543f,.002969f,.000742f},{.006717f,-.000008f,.005186f,.999964f}},
        {-1,-1,-1,{.114353f,-.039433f,-.000322f},{.003804f,.001413f,-.359996f,.932945f}}};
    unit(r.low.q);unit(r.high.q);return r;
}
// Keep the two visible profiles and the per-hair data format independent
// from the four physical mounts. Jason 1/2 are unchanged. Lucia 3/4 use her
// own native local translations AND complete rotations, measured with no
// eyewear writes. The sliders can move only the raised endpoint.
constexpr int mountFor(int actor,int profile){return actor==0?profile+2:profile;}
inline Pair63 baseFor(int mount){
    if(mount<3)return reference64();
    // Lucia, 7C0F552B, 1D013211 (close) and CAD7DF59 (full).
    Pair63 r=mount==3?Pair63{
        {-1,-1,-1,{-0.001468320f,-0.002257153f,-0.000673376f},{-0.002557710f,0.000054329f,-0.021447824f,0.999766707f}},
        {-1,-1,-1,{0.101643533f,-0.040534724f,-0.000032257f},{0.000395558f,0.000160796f,-0.377328277f,0.926079452f}}}:Pair63{
        {-1,-1,-1,{-0.001362319f,-0.002158154f,-0.000670809f},{-0.002544150f,0.000054301f,-0.021899166f,0.999756932f}},
        {-1,-1,-1,{0.111485608f,-0.039871898f,-0.000031560f},{0.000393424f,0.000159398f,-0.381121784f,0.924524784f}}};
    unit(r.low.q);unit(r.high.q);return r;
}
// Distances are in half-millimetres, tilt is in half-degrees.
struct Offset {
    int up=0,front=0,tilt=0;
    static constexpr int minUp=-4,maxUp=8,minFront=-6,maxFront=16,minTilt=-24,maxTilt=24;
    constexpr bool valid()const{
        return up>=minUp&&up<=maxUp&&front>=minFront&&front<=maxFront&&tilt>=minTilt&&tilt<=maxTilt&&
               (tilt%2==0||(tilt>=-6&&tilt<=6)); // retain the six legacy half-degree positions
    }
};
constexpr Offset defaults(int kind){return kind==2?Offset{2,5}:Offset{};}
// Half a 0.5 degree step in radians, for a unit quaternion.
constexpr float tiltStep=.00436332313f;
inline Point anchor(int kind,Offset amount){
    Point p=kind==2
        ?Point{-1,-1,-1,{.131392f,-.036372f,-.000346f},{.003762f,.001482f,-.382281f,.924037f}}
        :Point{-1,-1,-1,{.114722930f,-.038960371f,-.000317902f},{.003803890f,.001412623f,-.359995633f,.932945192f}};
    if(kind==3||kind==4)p=baseFor(kind).high;
    if(!amount.valid())amount=defaults(kind);
    p.p[0]+=.0005f*amount.up;
    p.p[1]+=.0005f*amount.front;
    if(amount.tilt){
        // Z spans the lens arms. Rotate relative to the preset, never the
        // previous frame, so 0 returns to its exact preset without drift.
        const float angle=tiltStep*amount.tilt, sn=std::sin(angle), cs=std::cos(angle);
        const auto q=p;
        p.q[0]=cs*q.q[0]-sn*q.q[1]; p.q[1]=cs*q.q[1]+sn*q.q[0];
        p.q[2]=cs*q.q[2]+sn*q.q[3]; p.q[3]=cs*q.q[3]-sn*q.q[2];
    }
    unit(p.q);return p;
}
inline bool at68(const Point& p,const Point& anchor){
    return inRange(p)&&millimetres(p,anchor)<.30f&&degrees(p,anchor)<.35f;
}
// On reloading an active lock, only accept the bounded per-actor grids as our own.
inline int displayKind(Point p){
    if(!inRange(p)||!unit(p.q))return 0;
    for(int kind:{1,2,3,4}){
        const auto start=anchor(kind,{});
        Offset v{int(std::round((p.p[0]-start.p[0])/.0005f)),
                 int(std::round((p.p[1]-start.p[1])/.0005f))};
        if(!v.valid())continue;
        // Recover the Z component of q * inverse(preset). q and -q are
        // equivalent. The final full-pose comparison rejects off-axis twists.
        const float* q=p.q;const float* r=start.q;
        float z=q[2]*r[3]-q[3]*r[2]-q[0]*r[1]+q[1]*r[0];
        float w=q[0]*r[0]+q[1]*r[1]+q[2]*r[2]+q[3]*r[3];
        if(w<0){w=-w;z=-z;}
        v.tilt=int(std::round(std::atan2(z,w)/tiltStep));
        if(v.valid()&&at68(p,anchor(kind,v)))return kind;
    }
    return 0;
}
inline bool isDisplay(const Point& p){return displayKind(p)!=0;}
// Validate the unmodified nose-to-hair arc. A tilt may change only the
// orientation of an already identified forehead target, in either direction.
// Unknown poses must pass the original raw-pair checks unchanged.
inline bool motionPath(const Pair63& pair,Pair63& path){
    path=pair;
    const bool up=pair.high.p[0]>pair.low.p[0];
    auto& top=up?path.high:path.low;
    const int kind=displayKind(top);
    if(!kind)return validPair(pair);
    const auto& nose=up?pair.low:pair.high;
    const auto stock=baseFor(kind).low;
    if(!inRange(nose)||!(millimetres(nose,stock)<9.f&&degrees(nose,stock)<8.f))return false;
    auto preset=anchor(kind,{});
    for(int j=0;j<4;++j)top.q[j]=preset.q[j];
    return validPair(path);
}
inline bool validMotion(const Pair63& p){
    Pair63 path;
    return motionPath(p,path);
}
inline int endpoint64(const Point& p){
    if(!inRange(p))return -1;
    const float x=p.p[0],y=p.p[1],z=p.p[2];
    if(std::abs(z)>.023f)return -1;
    if(std::hypot(x-.0549f,y-.1043f)<.030f)return 0;
    if(std::hypot(x-.1705f,y-.0615f)<.030f)return 1;
    return -1;
}
inline bool symmetrical64(const Frame& f,int bone){
    for(auto& a:f.points)if(a.parent==bone&&a.p[2]>.040f&&a.p[2]<.112f)
      for(auto& b:f.points)if(b.parent==bone&&b.p[2]<-.040f&&b.p[2]>-.112f&&
          std::abs(a.p[2]+b.p[2])<.025f&&std::abs(a.p[0]-b.p[0])<.030f&&
          std::abs(a.p[1]-b.p[1])<.030f)return true;
    return false;
}
// A named rig must have the correct hierarchy. Other rigs need a unique centre and
// an actual matching pair of side branches before their measured local pose is considered.
inline Rig64 match64(const Frame& f){
    Rig64 choice;int fits=0;
    if(f.head<0||f.base<=0||f.total<f.base)return {};
    for(auto& p:f.points){
        int e=endpoint64(p);
        if(e<0||p.bone<0||p.bone==f.head||p.bone>=f.base||p.slot<0||p.parent<0||p.parent==p.bone)continue;
        bool known=f.head==218&&f.base==560&&p.bone==290&&p.parent==289&&p.slot==290;
        if(known){
            for(auto& child:f.points)if(child.bone==291&&child.parent==290)
                return {p.bone,p.slot,p.parent,f.base,f.total,f.head,e==1,true};
        }
        if(!symmetrical64(f,p.bone))continue;
        choice={p.bone,p.slot,p.parent,f.base,f.total,f.head,e==1,true};++fits;
    }
    return fits==1?choice:Rig64{};
}
inline void multiply64(const float* a,const float* b,float* q){
    for(int i=0;i<3;++i){
        int j=(i+1)%3,k=(i+2)%3;
        q[i]=a[3]*b[i]+a[i]*b[3]+a[j]*b[k]-a[k]*b[j];
    }
    q[3]=a[3]*b[3]-a[0]*b[0]-a[1]*b[1]-a[2]*b[2];
}
inline Point transfer64(const Point& from,const Point& to,const Point& measured){
    const float inv[4]={-from.q[0],-from.q[1],-from.q[2],from.q[3]};
    float delta[4];multiply64(to.q,inv,delta);
    Point target=to;multiply64(delta,measured.q,target.q);unit(target.q);
    float offset[4]={measured.p[0]-from.p[0],measured.p[1]-from.p[1],measured.p[2]-from.p[2],0};
    const float back[4]={-delta[0],-delta[1],-delta[2],delta[3]};
    float tmp[4],rot[4];multiply64(delta,offset,tmp);multiply64(tmp,back,rot);
    for(int i=0;i<3;++i)target.p[i]+=rot[i];
    return target;
}
inline bool plan64(const Rig64& rig,Point actual,Pair63& result,const Pair63& ref=reference64()){
    if(!rig.matched||!inRange(actual)||!unit(actual.q))return false;
    const auto& start=rig.raised?ref.high:ref.low;
    // Reacquire our own displayed point after a rebind without transforming
    // the added displacement into the lower endpoint.
    if(rig.raised&&isDisplay(actual)){result=ref;return true;}
    if(millimetres(actual,start)>18.f||degrees(actual,start)>9.f)return false;
    // A tiny sampling difference should not override the native target.
    if(sameLocal(actual,start))result=ref;
    else if(rig.raised)result={transfer64(ref.high,ref.low,actual),actual};
    else result={actual,transfer64(ref.low,ref.high,actual)};
    return validPair(result)&&millimetres(result.high,ref.high)<24.f&&degrees(result.high,ref.high)<10;
}
// A nonzero outfit is not a reliable mission signal. Its permission is transient,
// only after a manual selection. No outfit/character context is persisted.
struct LookContext64 {
    uint32_t outfit=0;
    int look=-1;
    bool custom()const{return outfit!=0||look>=0;}
    bool sameAs(const LookContext64& b)const{return outfit==b.outfit&&look==b.look;}
    bool permits(const LookContext64& prior,bool sameSelection,bool pending)const{
        if(!pending&&!custom())return true;
        return sameSelection&&sameAs(prior);
    }
};
struct Setting64 {
    uint32_t item=0;
    bool enabled=false;
    bool selected(uint32_t id) const{return enabled&&id&&id==item;}
    void toggle(uint32_t id){if(id){enabled=!selected(id);item=id;}}
};
// Require actual callbacks from this generation following a reload.
inline bool verified64(unsigned long deliveries,int endpoint,bool raised=true){
    return deliveries>0&&endpoint==int(raised);
}
inline Pair63 aim64(const Pair63& pair,bool up){
    return up?pair:Pair63{pair.high,pair.low};
}
bool hands66(const Rig64&,float&,float&);
void report64();
void report67();
uint64_t clock67();
bool enable64(const Pair63& c,const Rig64& rig);
}
