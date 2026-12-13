#include "common.h"

Result simulateAging(const vector<Proc>& P, int q, int T) {
    int n = P.size();
    Result r{vector<int>(T, -1), vector<int>(n, -1)};   // Aging processes never finish, so finish stays -1

    vector<int> prio(n); // current priority of every process
    vector<int> waiting(n, 0); // time units each process has waited since it last ran
    vector<long> entered(n, -1); // when the process joined the ready list (order number)
    long counter = 0;// hands out the order numbers
    for (int i = 0; i < n; i++) prio[i] = P[i].service; // start with the initial priority

    // a process that arrives at time x joins the ready list at x, in input order
    auto admit = [&](int x) {
        for (int i = 0; i < n; i++)
            if (P[i].arrival == x) entered[i] = counter++;
    };

    int last = -1; // the process that ran in the previous turn
    int t = 0;
    while (t < T) {
        admit(t); // arrivals first
        if (last != -1) {
            prio[last] = P[last].service; // reset the picked priority to its initial
            entered[last] = counter++; // then the process that just ran joins the list behind them
        }

        // at first increase all ready processes priority
        // (the process that just ran is not increased)
        for (int i = 0; i < n; i++)
            if (P[i].arrival <= t && i != last) prio[i]++;

        // pick the highest,in case of ties look at the waiting time and pick the highest
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (P[i].arrival > t) continue; // not arrived yet, so not ready
            if (best == -1) { best = i; continue; }
            bool samePrio = (prio[i] == prio[best]);
            bool sameWait = samePrio && (waiting[i] == waiting[best]);
            if (prio[i] > prio[best] ||
               (samePrio && waiting[i] > waiting[best]) ||
               (sameWait && entered[i] < entered[best])) // still tied: whoever joined the ready list first
                best = i;
        }

        // nobody has arrived yet: the CPU idles for one unit of time
        if (best == -1) { t++; continue; }

        // "make the waiting time zero and run it for q times"
        waiting[best] = 0;
        for (int k = 0; k < q && t < T; k++) {
            if (k > 0) admit(t); // processes arriving in the middle of the turn join the list
            r.timeline[t] = best; // show it on the timeline
            // "in the same time calculate the waiting time of the other processes"
            for (int i = 0; i < n; i++)
                if (i != best && P[i].arrival <= t) waiting[i]++;
            t++;
        }
        last = best; // next turn starts with the reset + increase
    }
    return r;
}