// common.h - types and function declarations shared by every file
#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Proc { char name; int arrival, service; };   // for Aging, "service" holds the PRIORITY
struct Result { vector<int> timeline, finish; };    // timeline[t] = index of running process (-1 = nobody)
                                                    // finish[i]   = finish time of process i (-1 = not finished)

// Result simulateFCFS (const vector<Proc>& P, int T);
// Result simulateRR   (const vector<Proc>& P, int q, int T);
// Result simulateSPN  (const vector<Proc>& P, int T);
// Result simulateSRT  (const vector<Proc>& P, int T);
Result simulateHRRN (const vector<Proc>& P, int T);
Result simulateFB   (const vector<Proc>& P, int T, bool powerOfTwo);   // fb.cpp (FB-1 / FB-2i)
// Result simulateAging(const vector<Proc>& P, int q, int T);

Result simulate(int policy, int q, const vector<Proc>& P, int T);