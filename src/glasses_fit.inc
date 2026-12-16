// One optional override per protagonist and worn scalp. The eyewear,
// inventory, outfit, dye and transient ped handle are not preference keys.
using Offset=shadePose::Offset;
struct Fit {
    int kind=0;
    Offset delta{};
};
std::wstring fitFile(){return util::dataDir()+L"shades_up_fit.ini";}
std::string fitKey(int lead,uint32_t hair){
    return util::fmt("%s_%08X",lead?"jason":"lucia",hair);
}
Fit automaticFit(int lead,uint32_t hair){
    const int kind=hair65::automatic(lead,hair);
    return {kind,shadePose::defaults(shadePose::mountFor(lead,kind))};
}
std::string halfSteps(int n){
    return util::fmt("%s%d.%d",n<0?"-":"",std::abs(n)/2,(n%2)?5:0);
}
std::string encodeFit(const Fit& fit){
    return std::to_string(fit.kind)+","+halfSteps(fit.delta.up)+","+halfSteps(fit.delta.front)+","+halfSteps(fit.delta.tilt);
}
// A single small line is a complete record. Reject partial pairs, trailing
// junk and off-grid values. Do not apply an external edit during a hand sweep.
bool parseStep(const std::string& s,int& n){
    const size_t i=(!s.empty()&&(s[0]=='-'||s[0]=='+'))?1u:0u;
    if(s.size()<=i||s[i]<'0'||s[i]>'9')return false;
    size_t end=i+1;
    if(end<s.size()&&s[end]>='0'&&s[end]<='9')++end;
    auto frac=s.substr(end);
    if(!frac.empty()&&frac!=".0"&&frac!=".5")return false;
    const int whole=end==i+1?s[i]-'0':10*(s[i]-'0')+s[i+1]-'0';
    n=(whole*2+(frac==".5"))*(s[0]=='-'?-1:1);
    return true;
}
bool decodeFit(const std::string& s,Fit& fit){
    if(s.size()<5||s.size()>17||(s[0]!='1'&&s[0]!='2')||s[1]!=',')return false;
    auto sep=s.find(',',2);
    Fit f;f.kind=s[0]-'0';
    if(sep==std::string::npos||!parseStep(s.substr(2,sep-2),f.delta.up)||
       sep+1>=s.size())return false;
    const auto last=s.find(',',sep+1);
    if(!parseStep(s.substr(sep+1,last==std::string::npos?last:last-sep-1),f.delta.front))return false;
    // A legacy entry has no angle. Leave it untouched until that style is edited.
    if(last!=std::string::npos&&!parseStep(s.substr(last+1),f.delta.tilt))return false;
    if(!f.delta.valid())return false;
    fit=f;return true;
}
const char* fitHeader="# Eyewear by protagonist and hairstyle. One record per style.\n"
    "# jason_XXXXXXXX or lucia_XXXXXXXX = profile,up_mm,forward_mm,tilt_deg\n"
    "# 1 close, 2 full. Separate mounts for each actor. Defaults (0,0,0) except Jason full (1,2.5,0).\n"
    "# Up -2..4, forward -3..8 (0.5 mm), tilt -12..12 (1 degree).\n"
    "# Delete one record to restore its automatic fit. Keep format=2.\n";
struct Settings {
    util::Ini data;
    double pollAt=0;
    bool reload(double now){
        pollAt=now+.8;
        util::Ini ini;
        if(!ini.load(fitFile())){
            if(!data.kv.empty()||util::fileExists(fitFile()))return false;
            return true;
        }
        if(ini.get("format")!="1"&&ini.get("format")!="2")return false;
        for(const auto& row:ini.kv){
            if(row.first=="format")continue;
            Fit test;
            if(!decodeFit(row.second,test))return false;
        }
        data=std::move(ini);return true;
    }
    Fit get(int actor,uint32_t hair)const{
        auto fit=automaticFit(actor,hair);
        if(hair&&!data.kv.empty())decodeFit(data.get(fitKey(actor,hair)),fit);
        return fit;
    }
    bool save(int actor,uint32_t hair,const Fit& fit){
        auto next=data;
        const auto k=fitKey(actor,hair);
        next.set("format","2");
        if(encodeFit(fit)==encodeFit(automaticFit(actor,hair))){
            auto& rows=next.kv;
            rows.erase(std::remove_if(rows.begin(),rows.end(),[&](const auto& row){return row.first==k;}),rows.end());
        }else next.set(k,encodeFit(fit));
        // Kerosene writes a temporary file and atomically replaces the original.
        if(!next.save(fitFile(),fitHeader))return false;
        data=std::move(next);return true;
    }
} settings;
struct Editor {
    int lead=-1,kind=0;
    uint32_t hair=0;
    float up=0,front=0,tilt=0;
    void show(int actor,uint32_t scalp,const Fit& fit){
        lead=actor;hair=scalp;kind=fit.kind;
        up=.5f*fit.delta.up;front=.5f*fit.delta.front;tilt=.5f*fit.delta.tilt;
    }
    std::string caption()const{
        if(lead<0||!hair)return tr("先推起眼镜","Raise first");
        std::string text=lead?tr("杰森","Jason"):tr("露西娅","Lucia");
        text+=kind==2?tr(" · 厚发"," / Full"):tr(" · 贴头"," / Close");
        if(!settings.data.get(fitKey(lead,hair)).empty())text+=" *";
        return text;
    }
} editor;
enum class Edit {Height,Forward,Tilt,Switch,Reset};
void edit(Edit axis){
    if(scene78||playingScene78())return;
    auto revert=[](const char* zh,const char* en){
        if(editor.lead>=0&&editor.hair)
            editor.show(editor.lead,editor.hair,settings.get(editor.lead,editor.hair));
        else editor={};
        util::notify("%s",tr(zh,en));
    };
    const int actor=editor.lead;
    const auto hair=editor.hair;
    View v;
    if(actor<0||!hair||pending64>=0||!live.acquired||!live.confirmed||live.rig.start67||
       !high64[actor]||!prefs[actor].enabled)
        return revert("先把眼镜推到额头，等手放下再调","Raise your glasses and let the gesture finish.");
    if(!read(v,false)||actor!=v.lead||actor!=live.lead||v.p!=live.ped||v.model!=live.model||
       v.gear.scalp!=hair||!live.gear.same(v.gear)||!live.context.sameAs(v.context)||
       v.eyes[0].item!=live.item||!prefs[actor].selected(live.item))
        return revert("造型变化中，稍后再调","Appearance is changing. Try again shortly.");
    if(!settings.reload(util::now()))
        return revert("位置文件暂时无法读取，未保存","Cannot read the position file. No changes saved.");
    Fit f=settings.get(actor,hair);
    if(axis==Edit::Reset)f=automaticFit(actor,hair);
    else if(axis==Edit::Switch){f.kind=3-f.kind;f.delta=shadePose::defaults(shadePose::mountFor(actor,f.kind));}
    else if(f.kind!=editor.kind)
        return revert("档位刚变更，请再调一次","Profile changed. Adjust again.");
    else if(axis==Edit::Height)f.delta.up=int(std::round(editor.up*2.f));
    else if(axis==Edit::Forward)f.delta.front=int(std::round(editor.front*2.f));
    else f.delta.tilt=int(std::round(editor.tilt*2.f));
    if(!f.delta.valid()||!hair65::display691({live.pair.low,shadePose::anchor(shadePose::mountFor(actor,f.kind),f.delta)}))
        return revert("已到这副眼镜的调节边界","Outside this frame's adjustment range.");
    if(!settings.save(actor,hair,f))
        return revert("未能保存，已恢复原值","Could not save. Reverted.");
    editor.show(actor,hair,f);
    next64=0;
    if(axis==Edit::Reset)util::notify(tr("此发型已恢复默认","Automatic fit restored for this hairstyle."));
}
