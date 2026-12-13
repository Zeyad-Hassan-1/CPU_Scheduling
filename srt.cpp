#include "common.h"

namespace { // private to this file
struct Process {
    char name;
    int arrival;
    int service;
    int start;
    int finish;
    int remaining;
};
}

Result simulateSRT(const vector<Proc>& P, int T) {
    int n = P.size();
    int lastInstant = T;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].name = P[i].name;
        p[i].arrival = P[i].arrival;
        p[i].service = P[i].service;
        p[i].start = -1;
        p[i].finish = -1;
        p[i].remaining = p[i].service;
    }

    vector<vector<char>> timeline(n, vector<char>(lastInstant + 1, ' '));

    int currentTime = 0;
    int completed = 0;

    // Scheduling
    while (completed < n && currentTime < lastInstant) {
        int best = -1;

        // Find shortest remaining time
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= currentTime && p[i].remaining > 0) {
                if (best == -1 || p[i].remaining < p[best].remaining) {
                    best = i;
                }
            }
        }

        // no process ready
        if (best == -1) {
            currentTime++;
            continue;
        }

        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= currentTime && p[i].remaining > 0) {
                timeline[i][currentTime] = '.';
            }
        }

        timeline[best][currentTime] = '*';

        if (p[best].remaining == p[best].service) {
            p[best].start = currentTime;
        }

        p[best].remaining--;
        currentTime++;

        if (p[best].remaining == 0) {
            p[best].finish = currentTime;
            completed++;
        }
    }

    Result r{vector<int>(T, -1), vector<int>(n, -1)};
    for (int i = 0; i < n; i++) {
        r.finish[i] = p[i].finish; // stays -1 when it did not finish before the last instant
        for (int t = 0; t < T; t++) {
            if (timeline[i][t] == '*') r.timeline[t] = i;
        }
    }
    return r;
}



