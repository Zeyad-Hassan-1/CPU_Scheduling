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
    bool done;
};


void printCell(string value) {
    int spaces = 5 - value.length();
    int left = spaces / 2;
    int right = spaces - left;

    for (int i = 0; i < left; i++)
        cout << " ";

    cout << value;

    for (int i = 0; i < right; i++)
        cout << " ";
}

void printStats(vector<Process> p) {

    double totalTurnaround = 0;
    double totalNormTurn = 0;

    cout << "SPN" << endl;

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

    for (int i = 0; i < p.size(); i++) 
    {

      double turnaround = p[i].finish - p[i].arrival;

      double normTurn = turnaround / p[i].service;

      totalNormTurn += normTurn;

      cout << fixed << setprecision(2);

      if (normTurn < 10)
          cout << " ";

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
        p[i].done = false;
    }

    
    int currentTime = 0;
    int completed = 0;

    while (completed < n) {

        int best = -1;

        // Find the shortest arrived process
        for (int i = 0; i < n; i++) {

            if (p[i].arrival <= currentTime && p[i].done == false) {

                if (best == -1 ||
                    p[i].service < p[best].service) {

                    best = i;
                }
            }
        }

        // No process is ready
        if (best == -1) {
            currentTime++;
        }

        else {

           
            p[best].start = currentTime;

            p[best].finish =
                currentTime + p[best].service;

            currentTime = p[best].finish;

            p[best].done = true;

            completed++;
        }
    }
    if (mode == "stats") 
    {
    printStats(p);
    return 0;
    }

  
    vector<vector<char>> timeline(n, vector<char>(lastInstant+1, ' ')
    );

    for (int i = 0; i < n; i++) {

       // waiting time 
        for (int t = p[i].arrival;
             t < p[i].start && t <= lastInstant;
             t++) {

            if (t >= 0) {
                timeline[i][t] = '.';
            }
        }

        // Running time
        for (int t = p[i].start;t < p[i].finish && t <= lastInstant;t++) 
        {

            if (t >= 0) {
                timeline[i][t] = '*';
            }
        }
    }

    
    cout << "SPN   ";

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



