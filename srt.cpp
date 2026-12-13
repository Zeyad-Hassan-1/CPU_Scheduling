#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

struct Process {
    char name;
    int arrival;
    int service;
    int start;
    int finish;
    int remaining;
};


void printCell(string value) {
    int spaces = 5 - value.length();
    int left = spaces / 2;
    int right = spaces - left;

    for (int i = 0; i < left; i++) {
        cout << " ";
    }

    cout << value;

    for (int i = 0; i < right; i++) {
        cout << " ";
    }
}


void printStats(vector<Process> p) {

    double totalTurnaround = 0;
    double totalNormTurn = 0;

    cout << "SRT" << endl;

    cout << "Process    |";

    for (int i = 0; i < p.size(); i++) {
        printCell(string(1, p[i].name));
        cout << "|";
    }

    cout << endl;

    cout << "Arrival    |";

    for (int i = 0; i < p.size(); i++) {
        printCell(to_string(p[i].arrival));
        cout << "|";
    }

    cout << endl;

    cout << "Service    |";

    for (int i = 0; i < p.size(); i++) {
        printCell(to_string(p[i].service));
        cout << "|";
    }

    cout << " Mean|" << endl;

    cout << "Finish     |";

    for (int i = 0; i < p.size(); i++) {
        printCell(to_string(p[i].finish));
        cout << "|";
    }

    cout << "-----|" << endl;

    cout << "Turnaround |";

    for (int i = 0; i < p.size(); i++) {

        int turnaround = p[i].finish - p[i].arrival;

        totalTurnaround += turnaround;

        printCell(to_string(turnaround));
        cout << "|";
    }

    cout << " " << fixed << setprecision(2)
         << totalTurnaround / p.size() << "|" << endl;

    cout << "NormTurn   |";

    for (int i = 0; i < p.size(); i++) {

        double turnaround = p[i].finish - p[i].arrival;

        double normTurn = turnaround / p[i].service;

        totalNormTurn += normTurn;

        cout << fixed << setprecision(2);

        if (normTurn < 10) {
            cout << " ";
        }

        cout << normTurn << "|";
    }

    cout << " " << fixed << setprecision(2)
         << totalNormTurn / p.size() << "|" << endl;

    cout << endl;
}

int main() {

    string mode;
    string policy;

    int lastInstant, n;

    
    getline(cin, mode);
    getline(cin, policy);

    cin >> lastInstant;
    cin >> n;
    cin.ignore();

    vector<Process> p(n);

    
    for (int i = 0; i < n; i++) {

        string line;

        getline(cin, line);

        stringstream ss(line);

        string nameText;
        string arrivalText;
        string serviceText;

        getline(ss, nameText, ',');
        getline(ss, arrivalText, ',');
        getline(ss, serviceText);

        p[i].name = nameText[0];

        stringstream(arrivalText) >> p[i].arrival;
        stringstream(serviceText) >> p[i].service;

        p[i].start = -1;
        p[i].finish = -1;

        
        p[i].remaining = p[i].service;
    }

    
    vector<vector<char>> timeline(n, vector<char>(lastInstant + 1, ' ')
    );

    int currentTime = 0;
    int completed = 0;

    // Scheduling
    while (completed < n && currentTime < lastInstant) {

        int best = -1;

        // Find shortest remaining time
        for (int i = 0; i < n; i++) {

            if (p[i].arrival <= currentTime &&
                p[i].remaining > 0) {

                if (best == -1 ||
                    p[i].remaining < p[best].remaining) {

                    best = i;
                }
            }
        }

        //  no process ready
        if (best == -1) {

            currentTime++;

            continue;
        }

        
        for (int i = 0; i < n; i++) {

            if (p[i].arrival <= currentTime &&
                p[i].remaining > 0) {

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

   
    if (mode == "stats") {

        printStats(p);

        return 0;
    }

   
    cout << "SRT   ";

    for (int t = 0; t <= lastInstant; t++) {

        cout << t % 10 << " ";
    }

    cout << endl;

    cout << string(48, '-') << endl;

    for (int i = 0; i < n; i++) {

        cout << p[i].name << "     ";

        for (int t = 0; t <= lastInstant; t++) {

            cout << "|" << timeline[i][t];
        }

        cout << endl;
    }

    cout << string(48, '-') << endl;

    cout << endl;

    return 0;
}



