Running the code

Open your terminal and navigate to the project folder:
    cd path/to/lab_4

Compile the program:
    g++ main.cpp algorithms.cpp -o scheduling

Run the program:
    ./scheduling



Intuition

We have 4 algorithms, FCFS, SJN, SRT, Round Robin
We are to compute for each job, th ewaiting time, and the turnaround time
Then the average waiting time and turnaround and put them in a table for easier comparisons of the different algorithms

Approach
- Have a job struct that keeps
    - jobID
    - arrivalTime
    - cpuCycle
    - finishTime
    - remaingTime (for preemptive algorithms)
    - startTime
    - waitingTime

- Have a jobReadyList that keeps the jobs in their ready state
- Have a jobWaitingQueue that keeps jobs that are waiting to be executed


FCFS Logic

    Non-preemptive: once a process starts, it runs to completion.

    Jobs are processed in order of arrival time.

    If CPU is idle, it waits until the next process arrives.

    For each job:

        Start time = max(previous job’s finish time, arrival time)

        Finish time = start time + CPU cycle

        Turnaround time = finish time − arrival time

        Waiting time = turnaround time − CPU cycle



Shortest Job Next (SJN)

    Type: Non-preemptive
    Rule: Among all jobs that have arrived, pick the one with the shortest CPU burst (job length).

    At any given time:

        If multiple jobs are waiting, choose the one with the smallest CPU cycle.

        If the CPU is idle, move time forward to the arrival of the next process.

        Once a job starts, it runs to completion (no interruption).


Shortest Remaining Time (SRT)

    Type: Preemptive (variant of SJF)
    Rule: Always run the job with the smallest remaining time.
    If a new job arrives with a shorter burst than the current job’s remaining time, it preempts the CPU.

    Logic:

        Track each job’s remainingTime.

        Continuously pick the job with the smallest remaining time among those that have arrived.

        Update waitingTime and finishTime dynamically.




Round Robin (RR)

    Type: Preemptive
    Rule: Each process gets a fixed time quantum (q).
    If it doesn’t finish in that time, it’s moved to the back of the queue.

    Logic:

        Maintain a ready queue (FIFO).

        Run each job for up to q ms.

        If new jobs arrive during execution, add them to the queue.

        If a job isn’t done, reinsert it at the end.

        Continue until all jobs finish.