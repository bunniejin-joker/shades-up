#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include "source/src/reach67.h"
using namespace reach67;
#define Check(x) do{if(!(x)){std::printf("FAIL line %d %s armFail=%d\n",__LINE__,#x,int(armFail67));std::exit(2);}}while(false)
static constexpr int N=32;
static const char* names[N]={"skel_l_upperarm","skel_l_forearm","skel_l_hand","skel_head","mount","skel_r_upperarm","lens",
  "skel_l_finger11","skel_l_finger12","skel_l_finger13",
  "skel_l_finger21","skel_l_finger22","skel_l_finger23",
  "skel_l_finger31","skel_l_finger32","skel_l_finger33",
  "skel_l_finger41","skel_l_finger42","skel_l_finger43",
  "rb_l_wrist01","rb_l_wrist02","rb_l_wrist03","parent","left sleeve","muscle","clothes","rightHand"};
struct Skel{uintptr_t obj=1;int n=N;unsigned count=N;};
int parents[N]={-1,0,1,-1,3,-1,4,2,7,8,2,10,11,2,13,14,2,16,17,1,1,1};
int boneIndex(uintptr_t,const char* s){for(int n=0;n<N&&names[n];++n)if(!strcmp(s,names[n]))return n;return -1;}
int parentOf(const Skel&,int n){return n>=0&&n<N?parents[n]:-1;}
int slotOf(const Skel&,int n){return n>=0&&n<N?n:-1;}
#include "source/src/reach67_body.inc"
struct Buffer{
 float table[2*N+1][12]{};
 float* l(int i){return table[i];}
 float* w(int i){return table[N+1+i];}
 void set(int i,V p,Q q){
    put(w(i),q);put(w(i)+4,p);
    const int j=parents[i];Q pa=j>=0?rot(w(j)):Q{};
    put(l(i),inverse(pa)*q);
    put(l(i)+4,rotate(inverse(pa),j>=0?p-vec(w(j)+4):p));
    l(i)[8]=l(i)[9]=l(i)[10]=1;
 }
 Node fk(int i){
    Node own{rot(l(i)),vec(l(i)+4)};
    if(parents[i]<0)return own;
    Node parent=fk(parents[i]);
    return {parent.q*own.q,parent.p+rotate(parent.q,own.p)};
 }
};
static Q spin(V axis,float a){
 unit(axis);V v=axis*std::sin(a*.5f);
 return {v.x,v.y,v.z,std::cos(a*.5f)};
}
static float turn(Q p,Q q){return 114.59156f*std::acos(clip(std::abs(dot(p,q))));}
static Buffer trial(float scale,float yaw,float pitch,float roll,float curl,float swing,float flex){
 Buffer b;V a={-.192f,-.012f,.184f};a=a*scale;
 V first{-std::cos(swing),std::sin(swing),0},second{-std::cos(swing+flex),std::sin(swing+flex),0};
 V e=a+first*(.299f*scale),w=e+second*(.265f*scale);Q q1,q2;
 Check(frame(first,{0,1,0},q1)&&frame(second,{0,1,0},q2));
 b.set(0,a,q1);b.set(1,e,q2);
 const Q h=q2*spin({1,0,0},roll);
 b.set(2,w,h);
 Q head=spin({0,0,1},pitch)*spin({1,0,0},yaw);
 b.set(3,{},head);b.set(4,rotate(head,{.0544f,.1014f,-.0007f}),head);
 b.set(5,{a.x,a.y,-a.z},q1);b.set(6,{},head);
 for(int i=0;i<4;i++){
    float s=scale*(i==3?.84f:1.f);
    V x{.094f*scale,(.0315f-.021f*i)*scale,0};
    for(int j=0;j<3;j++){
       Q q=spin({0,-1,0},curl*(j==0?.41f:j==1?1.16f:1.43f));
       b.set(7+3*i+j,w+rotate(h,x),h*q);
       x=x+rotate(q,{s*(j==0?.044f:.025f),0,0});
    }
 }
 for(int i=0;i<3;++i)b.set(19+i,e+(w-e)*(.95f-.20f*i),q2);
 return b;
}


int main(){
 Skel sk;shadePose::Rig64 rig;rig.head=3;rig.slot=6;rig.parent=4;auto arm=bind67(sk,rig);
 for(int test:{0,1,2,3}){
    float rotMax=0,elMax=0,wrMax=0,tipMax=0;int cnt=0,bad=0,rej=0;
    for(float twist:{-.62f,0.f,.62f})for(float size:{.9f,1.f,1.1f})
    for(int mode:{1,2,3,4})for(bool up:{false,true})for(float direction:{-1.f,1.f})
    for(float start:{0.f,1.55f,3.18f,4.7f}){
        auto pair=shadePose::baseFor(mode);pair.high=shadePose::anchor(mode,shadePose::defaults(mode));pair=shadePose::aim64(pair,up);
        Buffer last{};bool has=false;
        const int Nframes=test<2?120:int(duration*30/1000)+1;
        for(int k=0;k<=Nframes;k++){
            float u=float(k)/Nframes,time=k/30.f,wave=std::sin(time*6.f+start);
            float flex=test==0?-std::asin(.135f)+.12f*(u-.5f):test==1?.3f:.28f+.195f*std::sin(time*6.f+start-.4f);
            float yaw=direction*(test==1?1.26f+.10f*u:test==2?.65f*std::sin(2.95f*time+start):test==3?1.19f+.164f*std::sin(3.3f*time+start):0.f);
            float swing=test>=2?.20f*wave:0.f;
            Buffer b=trial(size,yaw,test<2?0.f:.13f*wave,twist,.51f,swing,flex);
            auto beat=phase(test<2?unsigned(240.f+start*70.f):unsigned(k*1000/30));beat.lift=up;
            auto lens=bridge(pair,beat.slide);
            if(beat.arm>.0001f&&!hand67(arm,uintptr_t(cnt+1),uintptr_t(b.table),N,lens,beat)){
                if(++rej<=2)printf("reject test=%d reason=%d yaw=%.2f t=%d\n",test,int(armFail67),yaw,k);
                has=false;continue;
            }
            if(has){
                float rr=0;
                for(int j=0;j<3;j++)rr=std::max(rr,turn(rot(b.l(j)),rot(last.l(j))));
                const float we=length(b.fk(1).p-last.fk(1).p),ww=length(b.fk(2).p-last.fk(2).p);
                const float wt=length(b.fk(12).p-last.fk(12).p);
                if((rr>(test<2?4.f:29.f)||ww>(test<2?.01f:.142f))&&++bad<4)
                    printf("jump test%d k%d %.2f yaw %.3f roll%.2f local %.1f %.1f %.1f wrist %.3f\n",test,k,start,yaw,twist,turn(rot(b.l(0)),rot(last.l(0))),turn(rot(b.l(1)),rot(last.l(1))),turn(rot(b.l(2)),rot(last.l(2))),ww);
                rotMax=std::max(rotMax,rr);elMax=std::max(elMax,we);wrMax=std::max(wrMax,ww);tipMax=std::max(tipMax,wt);
            }
            ++cnt;last=b;has=true;
        }
    }
    printf("case %d cnt %d max local/step %.3f elbow %.2f wrist %.2f tip %.2f mm bad %d rejected %d\n",test,cnt,rotMax,elMax*1000,wrMax*1000,tipMax*1000,bad,rej);
    Check(!bad&&!rej);
 }
}
