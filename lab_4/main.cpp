// Main file for the lab 4

#include <iostream>
#include <vector>
#include <iomanip>
#include "job.h"

// Function declarations (implemented in algorithms.cpp)
AlgorithmResult FCFS(std::vector<Job> jobs);
AlgorithmResult SJN(std::vector<Job> jobs);
AlgorithmResult SRT(std::vector<Job> jobs);
AlgorithmResult RoundRobin(std::vector<Job> jobs, int quantum);


int main() {
    std::vector<Job> jobs;
    jobs.push_back(Job("A", 0, 16));
    jobs.push_back(Job("B", 3, 2));
    jobs.push_back(Job("C", 5, 11));
    jobs.push_back(Job("D", 9, 6));

    // Collect results for each scheduling algorithm
    std::vector<AlgorithmResult> results;
    results.push_back(FCFS(jobs));
    results.push_back(SJN(jobs));
    results.push_back(SRT(jobs));
    results.push_back(RoundRobin(jobs, 8)); // quantum = 8ms

    // Print summary table (averages per algorithm)
    std::cout << "\n================ Summary Table ================\n";
    std::cout << std::left << std::setw(15) << "Algorithm"
              << std::setw(25) << "Avg Waiting Time (ms)"
              << std::setw(25) << "Avg Turnaround Time (ms)"
              << "\n";

    for (std::vector<AlgorithmResult>::iterator it = results.begin(); it != results.end(); ++it) {
        const AlgorithmResult &r = *it;
        std::cout << std::left << std::setw(15) << r.name
                  << std::setw(25) << std::fixed << std::setprecision(2) << r.avgWaitingTime
                  << std::setw(25) << std::fixed << std::setprecision(2) << r.avgTurnaroundTime
                  << "\n";
    }

    std::cout << "================================================\n";
    return 0;
}
