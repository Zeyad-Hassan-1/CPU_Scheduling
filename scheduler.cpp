// scheduler.cpp - picks the right algorithm for a policy number
#include "common.h"

Result simulate(int policy, int q, const vector<Proc>& P, int T) {
    switch (policy) {
        // case 1: return simulateFCFS(P, T);
        // case 2: return simulateRR(P, q, T);
        // case 3: return simulateSPN(P, T);
        // case 4: return simulateSRT(P, T);
        case 5: return simulateHRRN(P, T);
        case 6: return simulateFB(P, T, false);
        case 7: return simulateFB(P, T, true);
        // default: return simulateAging(P, q, T);
    }
}