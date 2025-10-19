#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <queue>
#include <sstream>
#include <iomanip>
#include "job.h"

// Compare jobs by arrival time (shared by all algorithms)
static bool compareByArrival(const Job &a, const Job &b) {
    return a.arrivalTime < b.arrivalTime;
}

AlgorithmResult FCFS(std::vector<Job> jobs) {
    // FCFS (non-preemptive): run jobs in the order they arrive
    std::sort(jobs.begin(), jobs.end(), compareByArrival);

    int currentTime = 0;            // simulated clock (ms)
    double totalWaiting = 0;
    double totalTurnaround = 0;

    for (std::vector<Job>::iterator it = jobs.begin(); it != jobs.end(); ++it) {
        Job &job = *it;
        if (currentTime < job.arrivalTime) {
            currentTime = job.arrivalTime;
        }

        job.startTime = currentTime;                 // job starts as soon as CPU is free
        job.finishTime = job.startTime + job.cpuCycle;
        job.turnaroundTime = job.finishTime - job.arrivalTime;
        job.waitingTime = job.turnaroundTime - job.cpuCycle;

        totalWaiting += job.waitingTime;
        totalTurnaround += job.turnaroundTime;

        currentTime = job.finishTime;
    }

    double avgWait = totalWaiting / jobs.size();
    double avgTurn = totalTurnaround / jobs.size();

    // Print detailed per-job results 
    std::cout << "\n--- FCFS Scheduling ---\n";
    std::cout << std::left << std::setw(8) << "Job"
              << std::setw(12) << "Arrival"
              << std::setw(10) << "Burst"
              << std::setw(12) << "Start"
              << std::setw(12) << "Finish"
              << std::setw(12) << "Waiting"
              << std::setw(12) << "Turnaround"
              << "\n";

    for (std::vector<Job>::const_iterator it = jobs.begin(); it != jobs.end(); ++it) {
        const Job &job = *it;
        std::cout << std::left << std::setw(8) << job.id
                  << std::setw(12) << job.arrivalTime
                  << std::setw(10) << job.cpuCycle
                  << std::setw(12) << job.startTime
                  << std::setw(12) << job.finishTime
                  << std::setw(12) << job.waitingTime
                  << std::setw(12) << job.turnaroundTime
                  << "\n";
    }

    AlgorithmResult result;
    result.name = "FCFS";
    result.avgWaitingTime = avgWait;
    result.avgTurnaroundTime = avgTurn;
    return result;
}


AlgorithmResult SJN(std::vector<Job> jobs) {
    std::sort(jobs.begin(), jobs.end(), compareByArrival); // ensure deterministic ordering

    int currentTime = 0;   // simulated clock
    int completed = 0;     // number of finished jobs
    double totalWaiting = 0;
    double totalTurnaround = 0;
    int n = (int)jobs.size();

    std::vector<bool> done(n, false); // completion flags

    while (completed < n) {
        // Find all jobs that have arrived by currentTime and are not done
        int idx = -1;               // index of next job to run
        int minBurst = INT_MAX;     // smallest burst among arrived jobs

        for (int i = 0; i < n; ++i) {
            if (jobs[i].arrivalTime <= currentTime && !done[i]) {
                if (jobs[i].cpuCycle < minBurst) {
                    minBurst = jobs[i].cpuCycle;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // No job available, move time forward
            currentTime++;
            continue;
        }

        // Execute the selected job (non-preemptive)
        jobs[idx].startTime = currentTime;
        jobs[idx].finishTime = jobs[idx].startTime + jobs[idx].cpuCycle;
        jobs[idx].turnaroundTime = jobs[idx].finishTime - jobs[idx].arrivalTime;
        jobs[idx].waitingTime = jobs[idx].turnaroundTime - jobs[idx].cpuCycle;

        totalWaiting += jobs[idx].waitingTime;
        totalTurnaround += jobs[idx].turnaroundTime;

        currentTime = jobs[idx].finishTime;
        done[idx] = true;
        completed++;
    }

    double avgWait = totalWaiting / n;
    double avgTurn = totalTurnaround / n;

    // Print job details
    std::cout << "\n--- SJN (Shortest Job Next) Scheduling ---\n";
    std::cout << std::left << std::setw(8) << "Job"
              << std::setw(12) << "Arrival"
              << std::setw(10) << "Burst"
              << std::setw(12) << "Start"
              << std::setw(12) << "Finish"
              << std::setw(12) << "Waiting"
              << std::setw(12) << "Turnaround"
              << "\n";

    for (std::vector<Job>::const_iterator it = jobs.begin(); it != jobs.end(); ++it) {
        const Job &job = *it;
        std::cout << std::left << std::setw(8) << job.id
                  << std::setw(12) << job.arrivalTime
                  << std::setw(10) << job.cpuCycle
                  << std::setw(12) << job.startTime
                  << std::setw(12) << job.finishTime
                  << std::setw(12) << job.waitingTime
                  << std::setw(12) << job.turnaroundTime
                  << "\n";
    }

    AlgorithmResult result;
    result.name = "SJN";
    result.avgWaitingTime = avgWait;
    result.avgTurnaroundTime = avgTurn;
    return result;
}


AlgorithmResult SRT(std::vector<Job> jobs) {
    int n = (int)jobs.size();
    std::sort(jobs.begin(), jobs.end(), compareByArrival);

    int completed = 0;     // finished jobs count
    int currentTime = 0;   // simulated clock
    int prev = -1;         // previously running job index (unused for now)
    double totalWaiting = 0;
    double totalTurnaround = 0;

    std::vector<bool> done(n, false);

    while (completed < n) {
        int idx = -1;
        int minRemaining = INT_MAX;

        // Select job with shortest remaining time among those arrived
        for (int i = 0; i < n; ++i) {
            if (jobs[i].arrivalTime <= currentTime && !done[i]) {
                if (jobs[i].remainingTime < minRemaining) {
                    minRemaining = jobs[i].remainingTime;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // No job has arrived yet
            currentTime++;
            continue;
        }

        // First time this job runs: set start time
        if (jobs[idx].remainingTime == jobs[idx].cpuCycle) {
            jobs[idx].startTime = currentTime;
        }

        // Run for 1 time unit (preemptive policy may switch next tick)
        jobs[idx].remainingTime--;
        currentTime++;

        // If the job finishes
        if (jobs[idx].remainingTime == 0) {
            jobs[idx].finishTime = currentTime;
            jobs[idx].turnaroundTime = jobs[idx].finishTime - jobs[idx].arrivalTime;
            jobs[idx].waitingTime = jobs[idx].turnaroundTime - jobs[idx].cpuCycle;

            totalWaiting += jobs[idx].waitingTime;
            totalTurnaround += jobs[idx].turnaroundTime;

            done[idx] = true;
            completed++;
        }
    }

    double avgWait = totalWaiting / n;
    double avgTurn = totalTurnaround / n;

    // Print details
    std::cout << "\n--- SRT (Shortest Remaining Time) Scheduling ---\n";
    std::cout << std::left << std::setw(8) << "Job"
              << std::setw(12) << "Arrival"
              << std::setw(10) << "Burst"
              << std::setw(12) << "Start"
              << std::setw(12) << "Finish"
              << std::setw(12) << "Waiting"
              << std::setw(12) << "Turnaround"
              << "\n";

    for (std::vector<Job>::const_iterator it = jobs.begin(); it != jobs.end(); ++it) {
        const Job &job = *it;
        std::cout << std::left << std::setw(8) << job.id
                  << std::setw(12) << job.arrivalTime
                  << std::setw(10) << job.cpuCycle
                  << std::setw(12) << job.startTime
                  << std::setw(12) << job.finishTime
                  << std::setw(12) << job.waitingTime
                  << std::setw(12) << job.turnaroundTime
                  << "\n";
    }

    AlgorithmResult result;
    result.name = "SRT";
    result.avgWaitingTime = avgWait;
    result.avgTurnaroundTime = avgTurn;
    return result;
}



AlgorithmResult RoundRobin(std::vector<Job> jobs, int quantum) {
    int n = (int)jobs.size();
    std::sort(jobs.begin(), jobs.end(), compareByArrival);

    std::queue<int> q;                 // ready queue of job indices
    std::vector<bool> inQueue(n, false); // membership tracking
    int currentTime = 0;               // simulated clock
    int completed = 0;                 // finished jobs count
    double totalWaiting = 0;
    double totalTurnaround = 0;

    q.push(0);
    inQueue[0] = true;
    currentTime = jobs[0].arrivalTime;

    while (!q.empty()) {
        int idx = q.front();
        q.pop();
        inQueue[idx] = false;

        // First time the job runs: align with arrival if CPU was idle
        if (jobs[idx].remainingTime == jobs[idx].cpuCycle) {
            jobs[idx].startTime = std::max(currentTime, jobs[idx].arrivalTime);
            currentTime = jobs[idx].startTime;
        }

        int execTime = std::min(quantum, jobs[idx].remainingTime);
        jobs[idx].remainingTime -= execTime;
        currentTime += execTime;

        // Enqueue any arrivals that became ready during this time slice
        for (int i = 0; i < n; ++i) {
            if (!inQueue[i] && !jobs[i].finishTime && jobs[i].arrivalTime <= currentTime && jobs[i].remainingTime > 0) {
                q.push(i);
                inQueue[i] = true;
            }
        }

        // If this job still has time left, requeue it
        if (jobs[idx].remainingTime > 0) {
            q.push(idx);
            inQueue[idx] = true;
        } else {
            // Job completed
            jobs[idx].finishTime = currentTime;
            jobs[idx].turnaroundTime = jobs[idx].finishTime - jobs[idx].arrivalTime;
            jobs[idx].waitingTime = jobs[idx].turnaroundTime - jobs[idx].cpuCycle;
            totalWaiting += jobs[idx].waitingTime;
            totalTurnaround += jobs[idx].turnaroundTime;
            completed++;
        }

        // If queue empties but work remains, jump forward to next arrival
        if (q.empty() && completed < n) {
            for (int i = 0; i < n; ++i) {
                if (jobs[i].remainingTime > 0) {
                    q.push(i);
                    inQueue[i] = true;
                    currentTime = std::max(currentTime, jobs[i].arrivalTime);
                    break;
                }
            }
        }
    }

    double avgWait = totalWaiting / n;
    double avgTurn = totalTurnaround / n;

    std::cout << "\n--- Round Robin Scheduling (q = " << quantum << "ms) ---\n";
    std::cout << std::left << std::setw(8) << "Job"
              << std::setw(12) << "Arrival"
              << std::setw(10) << "Burst"
              << std::setw(12) << "Start"
              << std::setw(12) << "Finish"
              << std::setw(12) << "Waiting"
              << std::setw(12) << "Turnaround"
              << "\n";

    for (std::vector<Job>::const_iterator it = jobs.begin(); it != jobs.end(); ++it) {
        const Job &job = *it;
        std::cout << std::left << std::setw(8) << job.id
                  << std::setw(12) << job.arrivalTime
                  << std::setw(10) << job.cpuCycle
                  << std::setw(12) << job.startTime
                  << std::setw(12) << job.finishTime
                  << std::setw(12) << job.waitingTime
                  << std::setw(12) << job.turnaroundTime
                  << "\n";
    }

    std::ostringstream name;
    name << "Round Robin (q=" << quantum << ")";
    AlgorithmResult result;
    result.name = name.str();
    result.avgWaitingTime = avgWait;
    result.avgTurnaroundTime = avgTurn;
    return result;
}
