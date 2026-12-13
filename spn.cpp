#include "common.h"

namespace { // private to this file
struct Process {
    char name;
    int arrival;
    int service;
    int start;
    int finish;
    bool done;
};
}

Result simulateSPN(const vector<Proc>& P, int T) {
    int n = P.size();

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].name = P[i].name;
        p[i].arrival = P[i].arrival;
        p[i].service = P[i].service;
        p[i].start = -1;
        p[i].finish = -1;
        p[i].done = false;
    }

    int currentTime = 0;
    int completed = 0;

    while (completed < n) {
        int best = -1;

        // Find the shortest arrived process
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= currentTime && p[i].done == false) {
                if (best == -1 || p[i].service < p[best].service) {
                    best = i;
                }
            }
        }

        // No process is ready
        if (best == -1) {
            currentTime++;
        } else {
            p[best].start = currentTime;
            p[best].finish = currentTime + p[best].service;
            currentTime = p[best].finish;
            p[best].done = true;
            completed++;
        }
    }

    // builds the Result from start/finish
    Result r{vector<int>(T, -1), vector<int>(n, -1)};
    for (int i = 0; i < n; i++) {
        if (p[i].finish <= T) r.finish[i] = p[i].finish; // finished inside the simulated time
        for (int t = p[i].start; t < p[i].finish && t < T; t++) // running period
            r.timeline[t] = i;
    }
    return r;
}



