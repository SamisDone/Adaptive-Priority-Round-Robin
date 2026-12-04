<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/media/banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/media/banner-light.svg">
    <img alt="Adaptive Priority RR. Seven CPU schedulers, one workload, compared side by side." src="docs/media/banner-light.svg" width="880">
  </picture>
</p>

<p align="center">
  A command-line CPU scheduling simulator in C++. Enter a set of processes, run one of seven scheduling algorithms or all of them at once, and get a Gantt chart with response, waiting and turnaround times for each. The seventh, Adaptive Priority Round Robin, is a variant of Round Robin written for this project.
</p>

<p align="center">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-15181c?style=flat-square">
  <img alt="Standard library only" src="https://img.shields.io/badge/dependencies-none-15181c?style=flat-square">
  <img alt="7 algorithms" src="https://img.shields.io/badge/algorithms-7-7c3aed?style=flat-square">
  <a href="LICENSE"><img alt="MIT License" src="https://img.shields.io/badge/license-MIT-15181c?style=flat-square"></a>
</p>

## The algorithms

| # | Algorithm | Preemptive |
|---|---|---|
| 1 | First Come, First Served (FCFS) | No |
| 2 | Shortest Job First (SJF) | No |
| 3 | Shortest Remaining Time First (preemptive SJF) | Yes |
| 4 | Priority | No |
| 5 | Priority | Yes |
| 6 | Round Robin | Yes, fixed time quantum |
| 7 | **Adaptive Priority Round Robin (APRR)** | Yes, fixed time quantum |
| 8 | Compare all of the above on the same input | |

For the priority algorithms, a **lower number means a higher priority**.

## Adaptive Priority Round Robin

Plain Round Robin is fair but blind: it hands out time slices in arrival order, so a nearly finished job can wait behind long ones. APRR keeps Round Robin's time quantum but chooses the next process by a priority it recalculates before every slice:

```
priority = 1 / remaining_time  +  0.1 × time_spent_waiting
```

- The `1 / remaining_time` term favours jobs that are close to finishing, so short jobs get out of the way quickly, as in SJF.
- The `0.1 × waiting` term grows the longer a process waits, so long jobs are not starved. This is a form of aging.
- Ties go to the process with less work left.

The priority you enter for each process is used by the two priority algorithms. APRR ignores it and works only from remaining time and waiting time.

## Example

Four processes, time quantum 3:

| Process | Arrival | Burst | Priority |
|---|---|---|---|
| P1 | 0 | 8 | 2 |
| P2 | 1 | 4 | 1 |
| P3 | 2 | 9 | 3 |
| P4 | 3 | 5 | 2 |

Round Robin and APRR on this input:

```
Round Robin
P1 [0-3] P2 [3-6] P3 [6-9] P4 [9-12] P1 [12-15] P2 [15-16] P3 [16-19] P4 [19-21] P1 [21-23] P3 [23-26]
Average waiting 13.50   average turnaround 20.00

Adaptive Priority Round Robin
P1 [0-3] P2 [3-6] P2 [6-7] P3 [7-10] P1 [10-13] P4 [13-16] P1 [16-18] P4 [18-20] P3 [20-23] P3 [23-26]
Average waiting  9.75   average turnaround 16.25
```

APRR lets P2 finish its last unit at once instead of sending it to the back of the queue, which cuts average waiting time by about 28% compared with plain Round Robin. The full comparison (option 8) for the same input:

| Algorithm | Avg. response | Avg. waiting | Avg. turnaround |
|---|---|---|---|
| FCFS | 8.75 | 8.75 | 15.25 |
| SJF | 7.75 | 7.75 | 14.25 |
| SJF, preemptive | 4.25 | 6.50 | 13.00 |
| Priority | 7.75 | 7.75 | 14.25 |
| Priority, preemptive | 6.00 | 7.00 | 13.50 |
| Round Robin | 3.00 | 13.50 | 20.00 |
| **APRR** | 4.25 | 9.75 | 16.25 |

APRR sits between Round Robin and SJF: much less waiting than Round Robin, while keeping a response time close to it. Preemptive SJF still wins on waiting time, but it needs to know every job's length in advance and can starve long jobs.

## Build and run

Any C++17 compiler works:

```sh
git clone https://github.com/SamisDone/Adaptive-Priority-Round-Robin.git
cd Adaptive-Priority-Round-Robin
g++ -std=c++17 -O2 -o aprr aprr.cpp
./aprr
```

The program asks for the number of processes, then the arrival time, burst time and priority of each, then the algorithm to run (1 to 8). Round Robin, APRR and the comparison also ask for a time quantum.

For each run it prints:

- a Gantt chart of which process ran in each interval,
- the start, end, response, waiting and turnaround time of every process,
- the averages of those times,
- the number of context switches.

## License

[MIT](LICENSE)
