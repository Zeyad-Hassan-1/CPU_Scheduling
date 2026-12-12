#include "common.h"
using namespace std;

struct Policy { int id, q; };

static string label(const Policy& p) {
    switch (p.id) {
        // case 1: return "FCFS";
        // case 2: return "RR-" + to_string(p.q);
        // case 3: return "SPN";
        // case 4: return "SRT";
        case 5: return "HRRN";
        case 6: return "FB-1";
        case 7: return "FB-2i";
        // default: return "Aging";
    }
}

// "trace": one row per process, '*' running, '.' ready, ' ' not in the system
static void printTrace(const Policy& pol, const vector<Proc>& P, int T, const Result& r) {
    printf("%-6s", label(pol).c_str());
    for (int t = 0; t <= T; t++) printf("%d ", t % 10);
    printf("\n");
    printf("%s\n", string(6 + 2 * (T + 1), '-').c_str());
    for (size_t i = 0; i < P.size(); i++) {
        printf("%-6c", P[i].name);
        for (int t = 0; t < T; t++) {
            char c = ' ';
            if (r.timeline[t] == (int)i) c = '*';
            else if (P[i].arrival <= t && (r.finish[i] == -1 || t < r.finish[i])) c = '.';
            printf("|%c", c);
        }
        printf("| \n");
    }
    printf("%s\n\n", string(6 + 2 * (T + 1), '-').c_str());
}

// "stats": finish / turnaround / normalized turnaround and their means
static void printStats(const Policy& pol, const vector<Proc>& P, const Result& r) {
    int n = P.size();
    printf("%s\n", label(pol).c_str());
    printf("Process    |"); for (auto& p : P) printf("  %c  |", p.name); printf("\n");
    printf("Arrival    |"); for (auto& p : P) printf("%3d  |", p.arrival); printf("\n");
    printf("Service    |"); for (auto& p : P) printf("%3d  |", p.service); printf(" Mean|\n");
    printf("Finish     |");
    for (int i = 0; i < n; i++) { if (r.finish[i] < 0) printf("  -  |"); else printf("%3d  |", r.finish[i]); }
    printf("-----|\n");
    double sumT = 0, sumN = 0; int cnt = 0;
    printf("Turnaround |");
    for (int i = 0; i < n; i++) {
        if (r.finish[i] < 0) { printf("  -  |"); continue; }
        int tr = r.finish[i] - P[i].arrival; sumT += tr; cnt++;
        printf("%3d  |", tr);
    }
    printf("%5.2f|\n", cnt ? sumT / cnt : 0.0);
    printf("NormTurn   |");
    for (int i = 0; i < n; i++) {
        if (r.finish[i] < 0) { printf("  -  |"); continue; }
        double nt = double(r.finish[i] - P[i].arrival) / P[i].service; sumN += nt;
        printf("%5.2f|", nt);
    }
    printf("%5.2f|\n\n", cnt ? sumN / cnt : 0.0);
}

int main() {
    string mode, policies;
    int T, n;
    getline(cin, mode);
    getline(cin, policies);
    cin >> T >> n;
    vector<Proc> P(n);
    for (int i = 0; i < n; i++) {
        string line; cin >> line;
        for (char& c : line) if (c == ',') c = ' ';
        istringstream is(line);
        string nm; is >> nm >> P[i].arrival >> P[i].service;
        P[i].name = nm[0];
    }
    // trim CR/spaces from the mode line
    while (!mode.empty() && isspace((unsigned char)mode.back())) mode.pop_back();

    vector<Policy> list;
    {   // "1,2-4,6" -> policies
        for (char& c : policies) if (c == ',') c = ' ';
        istringstream ps(policies); string tok;
        while (ps >> tok) {
            Policy p{0, 1};
            size_t dash = tok.find('-');
            p.id = stoi(tok.substr(0, dash));
            if (dash != string::npos) p.q = stoi(tok.substr(dash + 1));
            list.push_back(p);
        }
    }
    for (auto& pol : list) {
        Result r = simulate(pol.id, pol.q, P, T);
        if (mode == "trace") printTrace(pol, P, T, r);
        else printStats(pol, P, r);
    }
    return 0;
}