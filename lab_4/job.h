#ifndef JOB_H
#define JOB_H

#include <string>

struct Job {
    std::string id;      // job identifier
    int arrivalTime;     // arrival time (ms)
    int cpuCycle;        // CPU burst length (ms)
    int startTime;       // first time the job starts running
    int finishTime;      // completion time
    int waitingTime;     // total time spent waiting
    int turnaroundTime;  // finish - arrival
    int remainingTime;   // remaining CPU time (used by preemptive algorithms)

    Job(std::string i, int a, int c) {
        id = i;
        arrivalTime = a;
        cpuCycle = c;
        remainingTime = c;     // initialize remaining time to full burst
        startTime = -1;        // not started yet
        finishTime = 0;
        waitingTime = 0;
        turnaroundTime = 0;
    }
};

struct AlgorithmResult {
    std::string name;       // algorithm name
    double avgWaitingTime;  // average waiting time across jobs
    double avgTurnaroundTime; // average turnaround time across jobs
};


#endif
