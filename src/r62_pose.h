#pragma once
#include <cmath>
#include <algorithm>
#include <vector>
namespace shadePose {
struct Point {
    int bone=-1,parent=-1,slot=-1;
    float p[3]{},q[4]{0,0,0,1};
};
struct Frame {
    Point mount;bool mounted=false;
    int total=0,base=0,head=-1;
    std::vector<Point> points;
    bool fits(const Frame& b)const{return head>=0&&head==b.head&&base==b.base&&total==b.total;}
};
inline bool unit(float* q){
    float n=0;for(int i=0;i<4;++i)n+=q[i]*q[i];
    if(!(n>.90f&&n<1.10f))return false;
    for(int i=0;i<4;++i)q[i]/=std::sqrt(n);
    return true;
}
inline bool local(const Point& h,Point& b){
    float c[4]={-h.q[0],-h.q[1],-h.q[2],h.q[3]};
    if(!unit(c)||!unit(b.q))return false;
    float v[3],t[3],q[4];
    for(int i=0;i<3;i++)v[i]=b.p[i]-h.p[i];
    if(!(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]<.42f*.42f))return false;
    for(int i=0;i<3;i++){
        int j=(i+1)%3,k=(i+2)%3;
        t[i]=2*(c[j]*v[k]-c[k]*v[j]);
        q[i]=c[3]*b.q[i]+c[i]*b.q[3]+c[j]*b.q[k]-c[k]*b.q[j];
    }
    q[3]=c[3]*b.q[3]-c[0]*b.q[0]-c[1]*b.q[1]-c[2]*b.q[2];
    for(int i=0;i<3;i++){
        int j=(i+1)%3,k=(i+2)%3;
        b.p[i]=v[i]+c[3]*t[i]+c[j]*t[k]-c[k]*t[j];
    }
    for(int i=0;i<4;++i)b.q[i]=q[i];
    return unit(b.q);
}
inline float millimetres(const Point& a,const Point& b){
    float d=0;for(int i=0;i<3;++i){float x=a.p[i]-b.p[i];d+=x*x;}return 1000*std::sqrt(d);
}
inline float degrees(const Point& a,const Point& b){
    float dot=0;for(int i=0;i<4;++i)dot+=a.q[i]*b.q[i];
    return 114.591559f*std::acos(std::min(1.f,std::fabs(dot)));
}
struct Stable {Point at; float mm=0,angle=0;};
struct Cluster {
    int marks=0;
    Frame first;
    std::vector<Stable> kept;
    void include(const Frame& b){
        if(!marks){first=b;for(auto& p:b.points)kept.push_back({p});}
        else{
            std::vector<Stable> stay;
            size_t i=0;
            for(auto a:kept){
                while(i<b.points.size()&&b.points[i].bone<a.at.bone)++i;
                if(i==b.points.size())break;
                auto& p=b.points[i];
                if(p.bone!=a.at.bone||p.parent!=a.at.parent||p.slot!=a.at.slot)continue;
                a.mm=std::max(a.mm,millimetres(a.at,p));a.angle=std::max(a.angle,degrees(a.at,p));
                if(a.mm<=9&&a.angle<=10)stay.push_back(a);
            }
            kept.swap(stay);
        }
        ++marks;
    }
};
struct Move{Point down,up;float mm,angle;};
inline std::vector<Move> diff(const Cluster& d,const Cluster& u){
    std::vector<Move> out;
    if(!d.first.fits(u.first)||d.marks<2||u.marks<2)return out;
    for(auto& a:d.kept)for(auto& b:u.kept){
        if(a.at.bone!=b.at.bone||a.at.parent!=b.at.parent||a.at.slot!=b.at.slot)continue;
        float mm=millimetres(a.at,b.at),angle=degrees(a.at,b.at);
        if((mm>=18&&mm>3*(a.mm+b.mm))||(angle>=16&&angle>3*(a.angle+b.angle)))out.push_back({a.at,b.at,mm,angle});
    }
    return out;
}
bool observe(Frame& frame);
}
