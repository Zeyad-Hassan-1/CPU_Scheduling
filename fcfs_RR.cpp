#include "common.h"

namespace { // private to this file
struct Process {
    string name;
    int arrival;
    int service;
    int start;
    int finish;
    int remaining;
};

void runFCFS(vector<Process>& processes) {
    int currentTime = 0;

    for (size_t i = 0; i < processes.size(); i++) {
        if (currentTime < processes[i].arrival) {
            currentTime = processes[i].arrival;
        }

        processes[i].start = currentTime;
        processes[i].finish = currentTime + processes[i].service;
        currentTime = processes[i].finish;
    }
}

void runRR(vector<Process>& processes, int quantum, int lastInstant, vector<vector<char>>& timeline) {
    queue<int> ready;

    int n = processes.size();
    int current = -1;
    int quantumLeft = 0;
    int completed = 0;
    int nextProcess = 0;
    int currentTime = 0;

    timeline.resize(n, vector<char>(lastInstant + 1, ' '));

    while (completed < n) {
        while (nextProcess < n && processes[nextProcess].arrival <= currentTime) {
            ready.push(nextProcess);
            nextProcess++;
        }

        // Check if the current process finished or used its quantum
        if (current != -1 && (processes[current].remaining == 0 || quantumLeft == 0)) {
            if (processes[current].remaining > 0) {
                ready.push(current);
            } else {
                completed++;
                processes[current].finish = currentTime;
            }

            current = -1;
        }

        // Select the next process
        if (current == -1 && !ready.empty()) {
            current = ready.front();
            ready.pop();
            quantumLeft = quantum;
        }

        if (current != -1) {
            if (currentTime <= lastInstant) {
                timeline[current][currentTime] = '*';
            }

            processes[current].remaining--;
            quantumLeft--;

            if (processes[current].remaining == 0) {
                processes[current].finish = currentTime + 1;
            }
        }

        // Processes waiting
        if (currentTime <= lastInstant) {
            for (int i = 0; i < n; i++) {
                if (i != current &&
                    processes[i].arrival <= currentTime &&
                    processes[i].remaining > 0) {
                    timeline[i][currentTime] = '.';
                }
            }
        }

        currentTime++;
    }
}
}

Result simulateFCFS(const vector<Proc>& P, int T) {
    int n = P.size();

    // Input is already sorted by arrival in the shared driver.
    vector<Process> processes;
    for (int i = 0; i < n; i++) {
        Process p;
        p.name = string(1, P[i].name);
        p.arrival = P[i].arrival;
        p.service = P[i].service;
        p.start = 0;
        p.finish = 0;
        p.remaining = p.service;
        processes.push_back(p);
    }

    runFCFS(processes);

    Result r{vector<int>(T, -1), vector<int>(n, -1)};
    for (int i = 0; i < n; i++) {
        if (processes[i].finish <= T) r.finish[i] = processes[i].finish;
        for (int t = processes[i].start; t < processes[i].finish && t < T; t++) {
            r.timeline[t] = i;
        }
    }
    return r;
}

Result simulateRR(const vector<Proc>& P, int q, int T) {
    int n = P.size();

    // Input is already sorted by arrival in the shared driver.
    vector<Process> processes;
    for (int i = 0; i < n; i++) {
        Process p;
        p.name = string(1, P[i].name);
        p.arrival = P[i].arrival;
        p.service = P[i].service;
        p.start = 0;
        p.finish = 0;
        p.remaining = p.service;
        processes.push_back(p);
    }

    vector<vector<char>> timeline;
    runRR(processes, q, T, timeline);

    Result r{vector<int>(T, -1), vector<int>(n, -1)};
    for (int i = 0; i < n; i++) {
        if (processes[i].finish <= T) r.finish[i] = processes[i].finish;
        for (int t = 0; t < T; t++) {
            if (timeline[i][t] == '*') r.timeline[t] = i;
        }
    }
    return r;
}




