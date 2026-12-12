// hrrn.cpp - HRRN (Highest Response Ratio Next): non-preemptive
#include "common.h"

Result simulateHRRN(const vector<Proc>& P, int T) {
    int n = P.size();
    Result r{vector<int>(T, -1), vector<int>(n, -1)};   // timeline all idle, nothing finished yet
    vector<bool> done(n, false);                        // done[i] = process i already ran (or was cut by T)

    int t = 0;
    while (t < T) {
        // calculate the ratio (W+s)/s for all ready processes and pick the highest
        // ready = arrived (arrival <= t) and not finished; W = t - arrival; s = service
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (done[i] || P[i].arrival > t) continue;  // not ready: finished already or not arrived yet
            if (best == -1) { best = i; continue; }     // first ready process is the best so far

            // compare (Wi+si)/si with (Wb+sb)/sb without dividing:
            // (Wi+si)/si > (Wb+sb)/sb  <=>  (Wi+si)*sb > (Wb+sb)*si
            double ratioI = double(t - P[i].arrival + P[i].service) / P[i].service;
            double ratioBest = double(t - P[best].arrival + P[best].service) / P[best].service;

            // in the ties take the input order
            if (ratioI > ratioBest) best = i;
        }

        // nobody is ready yet
        if (best == -1) { t++; continue; }

        // run it till its end
        int ran = 0;
        while (ran < P[best].service && t < T) {
            r.timeline[t] = best; // show it on the timeline
            t++;
            ran++;
        }
        done[best] = true;
        if (ran == P[best].service) r.finish[best] = t; // finished inside the simulated time

        // after it finished re-calculate the ratio again
    }
    return r;
}