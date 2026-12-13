#include <sstream>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <queue>

using namespace std;

struct Process {
    string name;
    int arrival;
    int service;
    int start;
    int finish;
    int remaining;
};

void readProcesses(vector<Process>& processes, int n) {

    string line;

   
    getline(cin, line);

    for (int i = 0; i < n; i++) {

        Process p;

        getline(cin, line);

        stringstream ss(line);

        
        getline(ss, p.name, ',');

      
        ss >> p.arrival;

        
        ss.ignore();

        
        ss >> p.service;

        p.start = 0;
        p.finish = 0;
        p.remaining = p.service;

        processes.push_back(p);
    }
}


void sortByArrival(vector<Process>& processes) {

    int n = processes.size();

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (processes[j].arrival > processes[j + 1].arrival) {

                Process temp = processes[j];

                processes[j] = processes[j + 1];

                processes[j + 1] = temp;
            }
        }
    }
}

void runFCFS(vector<Process>& processes) {

    int currentTime = 0;

    for (size_t  i = 0; i < processes.size(); i++) {

       
        if (currentTime < processes[i].arrival) {
            currentTime = processes[i].arrival;
        }

        processes[i].start = currentTime;

        processes[i].finish = currentTime + processes[i].service;

        currentTime = processes[i].finish;
    }
}
void runRR(vector<Process>& processes, int quantum,int lastInstant, vector<vector<char>>& timeline) {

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

        //  Check if the current process finished or used its quantum
        if (current != -1 && (processes[current].remaining == 0 || quantumLeft == 0)) {

            if (processes[current].remaining > 0) {
                ready.push(current);
            }
            else {
                completed++;
                processes[current].finish = currentTime;
            }

            current = -1;
        }

        //  Select the next process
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

        //  processes  waiting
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

void printTrace(vector<Process>& processes, int lastInstant) {

    cout << "FCFS  ";

    
    for (int t = 0; t <= lastInstant; t++) {
        cout << t % 10 << " ";
    }

    cout << endl;

    cout << "------------------------------------------------" << endl;

    
    for (size_t  i = 0; i < processes.size(); i++) {

        cout << left << setw(6) << processes[i].name;

        for (int t = 0; t <= lastInstant; t++) {

            cout << "|";

            if (t >= processes[i].start && t < processes[i].finish) {
                cout << "*";
            }
            else if (t >= processes[i].arrival && t < processes[i].start) {
                cout << ".";
            }
            else {
                cout << " ";
            }
        }

        cout << endl;
    }

    cout << "------------------------------------------------" << endl;
    cout << endl;
}

void printRRTrace(vector<Process>& processes,vector<vector<char>>& timeline,int lastInstant, int quantum) {

    cout << "RR-" << quantum << "  ";

    for (int t = 0; t <= lastInstant; t++) {
        cout << t % 10 << " ";
    }

    cout << endl;
    cout << "------------------------------------------------" << endl;

    for (size_t i = 0; i < processes.size(); i++) {

        cout << left << setw(6) << processes[i].name;

        for (int t = 0; t <= lastInstant; t++) {
            cout << "|" << timeline[i][t];
        }

        cout << endl;
    }

    cout << "------------------------------------------------" << endl;
    cout << endl;
}


void printRow(string title, vector<int>& values) {

    cout << left << setw(11) << title << "|";

    for (size_t i = 0; i < values.size(); i++) {
        cout << " " << right << setw(2) << values[i] << "  |";
    }

    cout << endl;
}


void printStats(vector<Process>& processes) {

    int n = processes.size();

    vector<int> arrival;
    vector<int> service;
    vector<int> finish;
    vector<int> turnaround;

    double totalTurnaround = 0;
    double totalNormTurn = 0;

    
    for (int i = 0; i < n; i++) {

        arrival.push_back(processes[i].arrival);

        service.push_back(processes[i].service);

        finish.push_back(processes[i].finish);

        int turn = processes[i].finish - processes[i].arrival;

        turnaround.push_back(turn);

        totalTurnaround += turn;

        totalNormTurn += (double)turn / processes[i].service;
    }
       
    
   
    cout << "FCFS" << endl;

    cout << left << setw(11) << "Process" << "|";

    for (int i = 0; i < n; i++) {
        cout << "  " << processes[i].name << "  |";
    }

    cout << endl;
    

     printRow("Arrival", arrival);
    
    
    cout << left << setw(11) << "Service" << "|";

    for (int i = 0; i < n; i++) {
        cout << " " << right << setw(2) << service[i] << "  |";}

    cout << " Mean|" << endl;

    cout << left << setw(11) << "Finish" << "|"; 

    for (int i = 0; i < n; i++) {
      cout << " " << right << setw(2) << finish[i] << "  |";
    }

    cout << "-----|" << endl;

    cout << left << setw(11) << "Turnaround" << "|";

    for (int i = 0; i < n; i++) {
       cout << " " << right << setw(2) << turnaround[i] << "  |";;
    }

    cout << fixed << setprecision(2);
    cout << right << setw(5) << totalTurnaround / n << "|" << endl;

    cout << left << setw(11) << "NormTurn" << "|";

   for (int i = 0; i < n; i++) {

     double normTurn = (double)turnaround[i] / service[i];

     cout << right << fixed << setprecision(2)
         << setw(5) << normTurn << "|";
}

     cout << right << fixed << setprecision(2)
       << setw(5) << totalNormTurn / n << "|" << endl;
       cout << endl;
       }
       
void printRRStats(vector<Process>& processes, int quantum) {

    int n = processes.size();

    vector<int> arrival;
    vector<int> service;
    vector<int> finish;
    vector<int> turnaround;

    double totalTurnaround = 0;
    double totalNormTurn = 0;

    for (int i = 0; i < n; i++) {

        arrival.push_back(processes[i].arrival);
        service.push_back(processes[i].service);
        finish.push_back(processes[i].finish);

        int turn = processes[i].finish - processes[i].arrival;

        turnaround.push_back(turn);

        totalTurnaround += turn;
        totalNormTurn += (double)turn / processes[i].service;
    }

    cout << "RR-" << quantum << endl;

    cout << left << setw(11) << "Process" << "|";

    for (int i = 0; i < n; i++) {
        cout << "  " << processes[i].name << "  |";
    }

    cout << endl;

    printRow("Arrival", arrival);

    cout << left << setw(11) << "Service" << "|";

    for (int i = 0; i < n; i++) {
        cout << " " << right << setw(2) << service[i] << "  |";
    }

    cout << " Mean|" << endl;

    cout << left << setw(11) << "Finish" << "|";

    for (int i = 0; i < n; i++) {
        cout << " " << right << setw(2) << finish[i] << "  |";
    }

    cout << "-----|" << endl;

    cout << left << setw(11) << "Turnaround" << "|";

    for (int i = 0; i < n; i++) {
        cout << " " << right << setw(2) << turnaround[i] << "  |";
    }

    cout << fixed << setprecision(2);
    cout << right << setw(5) << totalTurnaround / n << "|" << endl;

    cout << left << setw(11) << "NormTurn" << "|";

    for (int i = 0; i < n; i++) {

        double normTurn = (double)turnaround[i] / service[i];

        cout << right << fixed << setprecision(2)
             << setw(5) << normTurn << "|";
    }

    cout << right << fixed << setprecision(2)
         << setw(5) << totalNormTurn / n << "|" << endl;

    cout << endl;
}       



   int main() {

    string mode;
    string policyLine;

    int lastInstant;
    int n;

    cin >> mode;
    cin >> policyLine;
    cin >> lastInstant;
    cin >> n;

    int policy = policyLine[0] - '0';
    int quantum = 1;

   
    for (size_t  i = 0; i < policyLine.length(); i++) {

        if (policyLine[i] == '-') {

            quantum = 0;

            for (size_t  j = i + 1; j < policyLine.length(); j++) {
                quantum = quantum * 10 + (policyLine[j] - '0');
            }

            break;
        }
    }

    vector<Process> processes;

    readProcesses(processes, n);

    sortByArrival(processes);

    if (policy == 1) {

        runFCFS(processes);

        if (mode == "trace") {
            printTrace(processes, lastInstant);
        }
        else if (mode == "stats") {
            printStats(processes);
        }
    }

    else if (policy == 2) {

    vector<vector<char>> timeline;

    runRR(processes, quantum, lastInstant, timeline);

    if (mode == "trace") {
        printRRTrace(processes, timeline, lastInstant, quantum);
    }
    else if (mode == "stats") {
        printRRStats(processes, quantum);
    }
}

    return 0;
}




