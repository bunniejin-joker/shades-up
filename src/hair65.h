#pragma once
#include "lens64.h"
#include <string>
#include <cstdio>
#include <utility>
namespace hair65 {
using shadePose::Point;
using shadePose::Pair63;
using shadePose::Rig64;
enum Group { Unknown, Hair, Aux, Cover, Glass };
inline Group group(uint32_t c){
    switch(c){
        case 0x864B03AEu:case 0x7C3689DCu:case 0xDCEE8C18u:
        case 0x38B84C7Du:case 0xCDECC238u:case 0x3C31D8BFu:return Hair;
        case 0xCDD4AEB5u:case 0x1B59D99Eu:case 0x589AD0AEu:
        case 0x83258230u:case 0x515C25F5u:case 0xD252B18Fu:return Aux;
        case 0x9925C067u:case 0x1D79B81Cu:case 0xF9C3EB12u:
        case 0x119F1244u:case 0xFC12C26Eu:case 0x6AA98185u:
        case 0x7505EF42u:case 0xAD29236Eu:case 0xD06BD5B2u:return Cover;
        case 0xD49A5421u:case 0xBE054C73u:case 0x1C1DD8CEu:
        case 0x7A4CDFC3u:case 0xBD36AE49u:case 0x3599A872u:return Glass;
        default:return Unknown;
    }
}
struct Gear {
    std::vector<uint64_t> cats[5];
    std::vector<std::string> keys;
    uint32_t scalp=0;
    bool ambiguous=false;
    void add(uint32_t cat,uint32_t item,bool keyed=false,uint64_t lo=0,uint32_t hi=0){
        Group g=group(cat);if(g==Unknown)return;
        cats[g].push_back((uint64_t(cat)<<32)|item);
        if(cat==0x864B03AEu&&item){
            if(scalp&&scalp!=item)ambiguous=true;
            scalp=item;
        }
        // Piece-key byte 10 is LOD. Never compare pointers or object addresses.
        if(keyed&&item&&uint32_t(lo)==item){
            char buf[64];std::snprintf(buf,sizeof buf,"%08X:%016llX:%08X",cat,(unsigned long long)lo,hi&0xFF00FFFFu);
            keys.emplace_back(buf);
        }
    }
    void finish(){
        for(auto& a:cats)std::sort(a.begin(),a.end());
        std::sort(keys.begin(),keys.end());if(ambiguous)scalp=0;
    }
    bool same(const Gear& b)const{
        for(int g=Hair;g<=Glass;g++)if(cats[g]!=b.cats[g])return false;
        return keys==b.keys;
    }
    std::string show(Group group)const{
        std::string s;
        for(uint64_t v:cats[group]){
            char buf[32];std::snprintf(buf,sizeof buf,"%08X:%08X",uint32_t(v>>32),uint32_t(v));
            if(!s.empty())s+=',';s+=buf;
        }
        return s.empty()?"-":s;
    }
};
inline bool sameRig(const Rig64& a,const Rig64& b){
    return a.matched&&b.matched&&a.head==b.head&&a.root==b.root&&a.parent==b.parent&&a.slot==b.slot&&a.base==b.base&&a.total==b.total;
}
inline bool usablePair(Pair63 p,const Pair63& ref=shadePose::reference64()){
    return shadePose::unit(p.low.q)&&shadePose::unit(p.high.q)&&shadePose::validPair(p)&&
        shadePose::millimetres(p.low,ref.low)<9&&shadePose::degrees(p.low,ref.low)<8&&
        shadePose::millimetres(p.high,ref.high)<18&&shadePose::degrees(p.high,ref.high)<9;
}
// Based on front hair volume at the frame, not length at the back.
// 0 unknown or different lead, 1 close, 2 full. Actor 1 Jason, actor 0 Lucia.
inline int catalog69(int actor,uint32_t scalp){
    if(actor!=0&&actor!=1)return 0;
    switch(scalp){
        case 0x02A9C05Cu:case 0x0666CDA6u:case 0x08B64701u:case 0x0AD3D798u:case 0x1037C777u:
        case 0x16C26E5Du:case 0x1DB87671u:case 0x1DF8FC92u:case 0x2049FB9Cu:case 0x24100908u:
        case 0x25C88D91u:case 0x282B1106u:case 0x29C6BDA7u:case 0x2EE74408u:case 0x30D31103u:
        case 0x30E2175Cu:case 0x317DA28Bu:case 0x3A9D2AD2u:case 0x3B76E107u:case 0x43376406u:
        case 0x450D4ACAu:case 0x481CCFC9u:case 0x49424D94u:case 0x4BCCDD45u:case 0x4DC45C70u:
        case 0x4FB4048Fu:case 0x5042810Fu:case 0x5437DE07u:case 0x55EA8B7Bu:case 0x56D3EE57u:
        case 0x597B4E72u:case 0x5B6E6FF1u:case 0x5FF9F58Bu:case 0x6324C736u:case 0x63B962EEu:
        case 0x645AA814u:case 0x6A8A0AABu:case 0x6D1EE72Fu:case 0x7C47AE26u:case 0x89D3BD7Cu:
        case 0x8F309024u:case 0x8FEDD572u:case 0x98834A42u:case 0x99B2E8FCu:case 0x9A08DDDEu:
        case 0xA0803A27u:case 0xA0FB660Au:case 0xA16F66BCu:case 0xA21A9B35u:case 0xA4058799u:
        case 0xA4C2048Eu:case 0xA5B50D5Cu:case 0xA5E30DC0u:case 0xAB945CBEu:case 0xAE893A57u:
        case 0xB3D8A9A3u:case 0xB5C4CB2Au:case 0xC128C443u:case 0xC176C4E7u:case 0xC25487C9u:
        case 0xC3AEC1FAu:case 0xC3B55DBDu:case 0xC81A2FCBu:case 0xC8C8B6D7u:case 0xC973CDF1u:
        case 0xCC9F8AB2u:case 0xCCE8414Eu:case 0xCF1D6034u:case 0xCF536098u:case 0xD710692Au:
        case 0xD8C4D7B9u:case 0xE13B8318u:case 0xE8159104u:case 0xEBF192E4u:case 0xEDF796F8u:
        case 0xFBBF3287u:case 0xFC9EBB2Eu:case 0xFF092F84u:
            return actor==1?1:0;
        case 0x0776D216u:case 0x07AC3411u:case 0x19D15847u:case 0x1A89F2EAu:case 0x1FD12783u:
        case 0x211EC1B3u:case 0x2800EF5Au:case 0x28D014D8u:case 0x34540D68u:case 0x3697B067u:
        case 0x3CF07332u:case 0x3F0A22D4u:case 0x43404776u:case 0x4471CC0Fu:case 0x448D8E9Bu:
        case 0x4C4ECAE2u:case 0x4D45DDC3u:case 0x4FDCECF8u:case 0x52AA6880u:case 0x5B0C7950u:
        case 0x6291E9E3u:case 0x684BD597u:case 0x685F13E9u:case 0x6DECE159u:case 0x73DC9FB7u:
        case 0x755EAF1Bu:case 0x78A8F1D5u:case 0x7D4F9F5Eu:case 0x8B49EECCu:case 0x8BB23C23u:
        case 0x8EFB448Au:case 0x90C24643u:case 0x963F2722u:case 0x99F3DAD5u:case 0x9A1FF76Au:
        case 0xAB8F7BDDu:case 0xAE3D0233u:case 0xAEF8B93Eu:case 0xB54C9127u:case 0xC095A5D1u:
        case 0xD4D9B2D2u:case 0xD6B0B4D1u:case 0xD7C5362Au:case 0xD86ED7CBu:case 0xDB488B59u:
        case 0xDBF7CD16u:case 0xE1040419u:case 0xE2E1E38Bu:case 0xE5AC8E82u:case 0xE6A55669u:
        case 0xE77F53FCu:case 0xF002201Bu:
            return actor==1?2:0;
        case 0x0099FBBCu:case 0x04978C49u:case 0x0532D9D4u:case 0x08FE0E70u:case 0x090CCD62u:
        case 0x0C517518u:case 0x0ED3B80Bu:case 0x140A2F46u:case 0x1435EDB4u:case 0x1A13788Bu:
        case 0x1D013211u:case 0x1E259C1Du:case 0x254BC70Bu:case 0x27CB6724u:case 0x29BD2A5Fu:
        case 0x2F59D6C2u:case 0x304FC071u:case 0x33C163F6u:case 0x36DAEACEu:case 0x3BFACEDAu:
        case 0x419FFB4Eu:case 0x41DD638Cu:case 0x4C940760u:case 0x57DCA7C7u:case 0x59A05B59u:
        case 0x61ADDDBEu:case 0x655EF880u:case 0x69D7CBBDu:case 0x78A96960u:case 0x8092D98Eu:
        case 0x8513909Bu:case 0x866E9471u:case 0x877BA630u:case 0x88EB8E49u:case 0x8BFE8FC2u:
        case 0x8F1EA0DAu:case 0x8F9032D6u:case 0x8FA094EFu:case 0x9121FB18u:case 0x9321322Fu:
        case 0x947D308Eu:case 0x96AA2F0Du:case 0x96D13416u:case 0xA67523E5u:case 0xA6BEB8F3u:
        case 0xACBF2958u:case 0xAE3555CFu:case 0xB85B7B98u:case 0xBD0EE48Cu:case 0xBD5DE29Fu:
        case 0xBF6FF707u:case 0xBF9D1D54u:case 0xC03607FFu:case 0xC0C178E0u:case 0xCC198669u:
        case 0xCD6EA270u:case 0xCFAEF1BAu:case 0xD3EC9FE9u:case 0xD5CE1398u:case 0xDB36E947u:
        case 0xDD5B5249u:case 0xDEEA2F5Cu:case 0xE2796878u:case 0xE5B081A3u:case 0xE69792B9u:
        case 0xE8CB50F5u:case 0xF1CC5E21u:case 0xF37F3A4Bu:case 0xF83D3604u:case 0xF95F2035u:
        case 0xFE4ADA00u:
            return actor==0?1:0;
        case 0x07F3877Bu:case 0x0A04CD26u:case 0x1B4DBFC8u:case 0x32E4D122u:case 0x4C3B26B0u:
        case 0x5063C02Au:case 0x59A58B7Fu:case 0x75E3010Bu:case 0x79C707CFu:case 0x89A8D826u:
        case 0x935C3E48u:case 0x990817B3u:case 0x9AB945D0u:case 0xB213371Au:case 0xB82FE78Du:
        case 0xC803C0B1u:case 0xCAD7DF59u:case 0xCDB118A2u:case 0xD037834Bu:case 0xD5DC5561u:
        case 0xDF486839u:case 0xE177AC06u:case 0xE2FDC745u:case 0xEAC54D48u:case 0xF2DD4D8Du:
        case 0xF627EE5Cu:case 0xFA00B62Eu:case 0xFBE074E4u:case 0xFC0BF729u:case 0xFDC422D2u:
            return actor==0?2:0;
        case 0x7605D5AEu:
            return 1;
        default:return 0;
    }
}
inline int automatic(int actor,uint32_t scalp){
    return catalog69(actor,scalp)==2?2:1;
}
inline bool display691(const Pair63& p){
    const int grid=shadePose::displayKind(p.high);
    if(!grid)return usablePair(p);
    const auto ref=shadePose::baseFor(grid);
    return shadePose::validMotion(p)&&usablePair({p.low,ref.high},ref);
}
// Old verified lower endpoints are read-only. Never write a raised adjustment
// back to the game data or use it to calibrate the lower endpoint.
inline std::string noseKey(int lead,uint64_t model,uint32_t glass,const Gear& gear,const Rig64& rig){
    if(!gear.scalp||gear.ambiguous||!glass||!model||!rig.matched)return {};
    char head[144];std::snprintf(head,sizeof head,"n1_%d_%016llX_%08X_%08X_%d_%d_%d_%d_%d",
        lead,(unsigned long long)model,gear.scalp,glass,rig.head,rig.root,rig.parent,rig.slot,rig.base);
    return std::string(head)+"_"+gear.show(Hair)+"_"+gear.show(Aux)+"_"+gear.show(Glass)+"_down";
}
inline bool decode(const std::string& text,Point& out){
    Point m;char tail=0;
    if(text.size()>180)return false;
#if defined(_MSC_VER)
    if(::sscanf_s(text.c_str(),"%f %f %f %f %f %f %f %c",&m.p[0],&m.p[1],&m.p[2],&m.q[0],&m.q[1],&m.q[2],&m.q[3],&tail,1u)!=7)return false;
#else
    if(std::sscanf(text.c_str(),"%f %f %f %f %f %f %f %c",&m.p[0],&m.p[1],&m.p[2],&m.q[0],&m.q[1],&m.q[2],&m.q[3],&tail)!=7)return false;
#endif
    if(!shadePose::inRange(m)||!shadePose::unit(m.q))return false;
    out=m;return true;
}
} // namespace hair65
