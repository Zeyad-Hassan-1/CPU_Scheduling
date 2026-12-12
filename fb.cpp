#include <bits/stdc++.h>
using namespace std;

struct Proc { char name; int arrival, service; };
struct Result { vector<int> timeline, finish; };   // timeline[t] = who runs at t (-1 = nobody)

// powerOfTwo = false -> FB-1   (every pick gets 1 unit)
// powerOfTwo = true  -> FB-2^i (a process picked from queue i gets 2^i units)
Result simulateFB(const vector<Proc>& P, int T, bool powerOfTwo) {
    int n = P.size();
    Result r{vector<int>(T, -1), vector<int>(n, -1)};

    vector<int> remaining(n);
    for (int i = 0; i < n; i++) remaining[i] = P[i].service;

    // "the list of all queues is also a queue that holds the other queues"
    vector<queue<int>> queues(1);

    // arrivals at time t go to queue 0, in input order (tie = input order)
    auto admit = [&](int t) {
        for (int i = 0; i < n; i++)
            if (P[i].arrival == t) queues[0].push(i);
    };

    int t = 0;
    admit(0);
    while (t < T) {
        // "check the queues from first to end, each one is FIFO"
        int lvl = -1;
        for (int l = 0; l < (int)queues.size(); l++)
            if (!queues[l].empty()) { lvl = l; break; }

        // "when nothing is ready, just skip this unit of time"
        if (lvl == -1) { t++; admit(t); continue; }

        int cur = queues[lvl].front();
        queues[lvl].pop();

        // "take the number of that queue: 2^2 = 4 slots, or less if remaining is less"
        int slice = powerOfTwo ? (1 << lvl) : 1;
        slice = min(slice, remaining[cur]);

        for (int k = 0; k < slice && t < T; k++) {
            r.timeline[t] = cur;                   // show it on the timeline
            remaining[cur]--;
            t++;
            admit(t);                              // arrivals are added BEFORE the kicked-out process
            if (remaining[cur] == 0) r.finish[cur] = t;
        }

        // "kick it out to the next queue if it still has service left,
        //  but only if somebody else is waiting; if it is alone it stays in its queue"
        if (remaining[cur] > 0) {
            bool othersReady = false;
            for (auto& qu : queues)
                if (!qu.empty()) othersReady = true;

            if (!othersReady) {
                queues[lvl].push(cur);                   // alone: same queue, fresh quantum
            } else {
                if (lvl + 1 == (int)queues.size()) queues.emplace_back();
                queues[lvl + 1].push(cur);               // someone waits: move down one queue
            }
        }
    }
    return r;
}
