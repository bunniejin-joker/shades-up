#pragma once
namespace shadeWarm {
// Used exclusively on the normal feature tick. Never schedule from an
// arbitrary worker or spin while waiting on a transition.
struct WarmWindow {
    unsigned phase=0, probes=0;
    double until=0, next=0;
    void begin(double now, bool selected) {
        phase=selected ? 1u : 0u;
        probes=0; until=now+10.0; next=now+0.24;
    }
    template<class Fade, class Step>
    void advance(double now, bool idle, Fade faded, Step step) {
        if (!phase) return;
        if (!idle || now>=until || probes>=40) { phase=0; return; }
        if (now<next) return;
        ++probes; next=now+0.25;
        if (!faded()) return;
        const bool ok=step(phase);
        phase=ok && phase<3 ? phase+1u : 0u;
    }
};
}
