#include<bits/stdc++.h>
using namespace std;

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int start_time = -1;
    int end_time = -1;
    int remaining_time;
    int response_time = -1;
    int waiting_time = 0;
    int turnaround_time = 0;
    bool completed = false;
    bool started = false;
    // Removed ratio and wait_count from struct — handled locally in APRR
};

// For Gantt chart
struct GanttEntry {
    int pid;
    int start_time;
    int end_time;
};

bool compareByArrival(const Process &a, const Process &b) {
    return a.arrival_time < b.arrival_time;
}

bool compareByBurst(const Process &a, const Process &b) {
    return a.burst_time < b.burst_time;
}

bool compareByPriority(const Process &a, const Process &b) {
    return a.priority < b.priority;
}

void printGanttChart(const vector<GanttEntry> &gantt) {
    cout << "\nGantt Chart:\n";
    for (const auto &entry : gantt) {
        cout << "P" << entry.pid << " [" << entry.start_time << "-" << entry.end_time << "] ";
    }
    cout << endl;
}

void printResults(vector<Process> &processes, const vector<GanttEntry> &gantt) {
    printGanttChart(gantt);

    float total_response = 0, total_waiting = 0, total_turnaround = 0;
    for (auto &p : processes) {
        p.turnaround_time = p.end_time - p.arrival_time;
        p.waiting_time = p.turnaround_time - p.burst_time;
        total_response += p.response_time;
        total_waiting += p.waiting_time;
        total_turnaround += p.turnaround_time;
        cout << "Process: P" << p.pid
             << " Start time: " << p.start_time
             << " End time: " << p.end_time
             << " Response Time: " << p.response_time
             << " Waiting time: " << p.waiting_time
             << " Turnaround time: " << p.turnaround_time << endl;
    }
    int n = processes.size();
    cout << fixed << setprecision(2);
    cout << "Average Response Time: " << total_response / n << endl;
    cout << "Average Waiting Time: " << total_waiting / n << endl;
    cout << "Average Turnaround Time: " << total_turnaround / n << endl;

    // Calculate number of context switches (transitions between different processes)
    int context_switches = 0;
    for (size_t i = 1; i < gantt.size(); i++) {
        if (gantt[i].pid != gantt[i-1].pid) {
            context_switches++;
        }
    }
    cout << "Number of Context Switches: " << context_switches << endl;
}

// 1. First Come First Serve (FCFS) Scheduling Algorithm
vector<Process> FCFS(vector<Process> processes) {
    sort(processes.begin(), processes.end(), compareByArrival);
    int current_time = 0;
    vector<GanttEntry> gantt;

    for (auto &p : processes) {
        if (current_time < p.arrival_time) {
            current_time = p.arrival_time;
        }

        p.start_time = current_time;
        p.response_time = p.start_time - p.arrival_time;
        p.end_time = current_time + p.burst_time;

        gantt.push_back({p.pid, current_time, p.end_time});
        current_time = p.end_time;
    }

    printResults(processes, gantt);
    return processes;
}

// 2. Non-Preemptive Shortest Job First (SJF) Scheduling Algorithm
vector<Process> SJF_NonPreemptive(vector<Process> processes) {
    int current_time = 0, completed = 0;
    int n = processes.size();
    vector<GanttEntry> gantt;

    for (auto &p : processes) {
        p.completed = false;
    }

    while (completed != n) {
        int idx = -1;
        int min_burst = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && processes[i].arrival_time <= current_time) {
                if (processes[i].burst_time < min_burst) {
                    min_burst = processes[i].burst_time;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            current_time++;
            continue;
        }

        processes[idx].start_time = current_time;
        processes[idx].response_time = processes[idx].start_time - processes[idx].arrival_time;
        processes[idx].end_time = current_time + processes[idx].burst_time;
        processes[idx].completed = true;

        gantt.push_back({processes[idx].pid, current_time, processes[idx].end_time});
        current_time = processes[idx].end_time;
        completed++;
    }

    printResults(processes, gantt);
    return processes;
}

// 3. Preemptive Shortest Job First (SJF) Scheduling Algorithm
vector<Process> SJF_Preemptive(vector<Process> processes) {
    int n = processes.size();
    int current_time = 0, completed = 0;
    vector<GanttEntry> gantt;

    // Initialize remaining burst times
    for (auto &p : processes) {
        p.remaining_time = p.burst_time;
        p.completed = false;
        p.started = false;
    }

    int last_pid = -1;
    int last_start = 0;

    while (completed != n) {
        int idx = -1;
        int min_burst = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && processes[i].arrival_time <= current_time) {
                if (processes[i].remaining_time < min_burst) {
                    min_burst = processes[i].remaining_time;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            current_time++;
            continue;
        }

        // If process is starting for the first time, record response time
        if (!processes[idx].started) {
            processes[idx].response_time = current_time - processes[idx].arrival_time;
            processes[idx].start_time = current_time;
            processes[idx].started = true;
        }

        if (last_pid != processes[idx].pid) {
            if (last_pid != -1) gantt.push_back({last_pid, last_start, current_time});
            last_start = current_time;
        }

        last_pid = processes[idx].pid;
        processes[idx].remaining_time--;
        current_time++;

        if (processes[idx].remaining_time == 0) {
            processes[idx].end_time = current_time;
            processes[idx].completed = true;
            completed++;

            gantt.push_back({processes[idx].pid, last_start, current_time});
            last_pid = -1;
        }
    }

    printResults(processes, gantt);
    return processes;
}

// 4. Non-Preemptive Priority Scheduling Algorithm
vector<Process> Priority_NonPreemptive(vector<Process> processes) {
    int n = processes.size();
    int current_time = 0, completed = 0;
    vector<GanttEntry> gantt;

    for (auto &p : processes) {
        p.completed = false;
    }

    while (completed != n) {
        int idx = -1;
        int highest_priority = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && processes[i].arrival_time <= current_time) {
                if (processes[i].priority < highest_priority) {
                    highest_priority = processes[i].priority;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            current_time++;
            continue;
        }

        processes[idx].start_time = current_time;
        processes[idx].response_time = processes[idx].start_time - processes[idx].arrival_time;
        processes[idx].end_time = current_time + processes[idx].burst_time;
        processes[idx].completed = true;

        gantt.push_back({processes[idx].pid, current_time, processes[idx].end_time});
        current_time = processes[idx].end_time;
        completed++;
    }

    printResults(processes, gantt);
    return processes;
}

// 5. Preemptive Priority Scheduling Algorithm
vector<Process> Priority_Preemptive(vector<Process> processes) {
    int n = processes.size();
    int current_time = 0, completed = 0;
    vector<GanttEntry> gantt;

    // Initialize remaining burst times
    for (auto &p : processes) {
        p.remaining_time = p.burst_time;
        p.completed = false;
        p.started = false;
    }

    int last_pid = -1;
    int last_start = 0;

    while (completed != n) {
        int idx = -1;
        int highest_priority = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && processes[i].arrival_time <= current_time) {
                if (processes[i].priority < highest_priority) {
                    highest_priority = processes[i].priority;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            current_time++;
            continue;
        }

        // If process is starting for the first time, record response time
        if (!processes[idx].started) {
            processes[idx].response_time = current_time - processes[idx].arrival_time;
            processes[idx].start_time = current_time;
            processes[idx].started = true;
        }

        if (last_pid != processes[idx].pid) {
            if (last_pid != -1) gantt.push_back({last_pid, last_start, current_time});
            last_start = current_time;
        }

        last_pid = processes[idx].pid;
        processes[idx].remaining_time--;
        current_time++;

        if (processes[idx].remaining_time == 0) {
            processes[idx].end_time = current_time;
            processes[idx].completed = true;
            completed++;

            gantt.push_back({processes[idx].pid, last_start, current_time});
            last_pid = -1;
        }
    }

    printResults(processes, gantt);
    return processes;
}

// 6. Round Robin Scheduling Algorithm
vector<Process> RoundRobin(vector<Process> processes, int quantum) {
    int n = processes.size();
    int current_time = 0, completed = 0;
    vector<GanttEntry> gantt;

    // Initialize remaining burst times
    for (auto &p : processes) {
        p.remaining_time = p.burst_time;
        p.completed = false;
        p.started = false;
    }

    // Sort by arrival time
    sort(processes.begin(), processes.end(), compareByArrival);

    queue<int> ready_queue;
    int idx = 0;

    // Add first processes to ready queue
    while (idx < n && processes[idx].arrival_time <= current_time) {
        ready_queue.push(idx);
        idx++;
    }

    // Continue until all processes are completed
    while (completed < n) {
        // If ready queue is empty, advance time
        if (ready_queue.empty()) {
            current_time++;
            while (idx < n && processes[idx].arrival_time <= current_time) {
                ready_queue.push(idx);
                idx++;
            }
            continue;
        }

        // Get the next process from ready queue
        int current_idx = ready_queue.front();
        ready_queue.pop();

        // If first time running, record response time
        if (!processes[current_idx].started) {
            processes[current_idx].response_time = current_time - processes[current_idx].arrival_time;
            processes[current_idx].start_time = current_time;
            processes[current_idx].started = true;
        }

        // Calculate execution time for this time slice
        int execution_time = min(quantum, processes[current_idx].remaining_time);

        // Add to Gantt chart
        gantt.push_back({processes[current_idx].pid, current_time, current_time + execution_time});

        // Update time and remaining burst time
        current_time += execution_time;
        processes[current_idx].remaining_time -= execution_time;

        // Add newly arrived processes to ready queue
        while (idx < n && processes[idx].arrival_time <= current_time) {
            ready_queue.push(idx);
            idx++;
        }

        // If process is not completed, add back to ready queue
        if (processes[current_idx].remaining_time > 0) {
            ready_queue.push(current_idx);
        } else {
            // Process is completed
            processes[current_idx].end_time = current_time;
            processes[current_idx].completed = true;
            completed++;
        }
    }

    printResults(processes, gantt);
    return processes;
}

// 7. Adaptive Priority Round Robin (APRR) Scheduling Algorithm
vector<Process> AdaptivePriorityRoundRobin(vector<Process> processes, int time_quantum) {
    int n = processes.size();
    int completed = 0;
    int current_time = 0;
    vector<GanttEntry> gantt;
    vector<int> wait_count(n, 0);

    // Initialize remaining times
    for (auto &p : processes) {
        p.remaining_time = p.burst_time;
        p.completed = false;
        p.started = false;
    }

    // Sort processes by arrival time
    sort(processes.begin(), processes.end(), compareByArrival);

    vector<int> ready_queue;
    int idx = 0; // tracks processes added to ready queue

    // Function to calculate priority
    auto calc_priority = [&](int i) {
        // priority = (1 / remaining_time) + 0.1 * wait_time
        int wait_time = current_time - processes[i].arrival_time - (processes[i].burst_time - processes[i].remaining_time);
        if (processes[i].remaining_time == 0) return -1.0f; // completed
        return (1.0f / processes[i].remaining_time) + 0.1f * wait_time;
    };

    int last_pid = -1;

    while (completed < n) {
        // Add newly arrived processes to ready_queue
        while (idx < n && processes[idx].arrival_time <= current_time) {
            ready_queue.push_back(idx);
            idx++;
        }

        if (ready_queue.empty()) {
            current_time++;
            continue;
        }

        // Calculate priorities and sort ready queue by descending priority, then by remaining time ascending
        sort(ready_queue.begin(), ready_queue.end(), [&](int a, int b) {
            float pa = calc_priority(a);
            float pb = calc_priority(b);
            if (pa == pb)
                return processes[a].remaining_time < processes[b].remaining_time;
            return pa > pb; // higher priority first
        });

        int current_idx = ready_queue.front();
        ready_queue.erase(ready_queue.begin());

        if (!processes[current_idx].started) {
            processes[current_idx].response_time = current_time - processes[current_idx].arrival_time;
            processes[current_idx].start_time = current_time;
            processes[current_idx].started = true;
        }

        // Execute process for time_quantum or remaining_time whichever smaller
        int exec_time = min(time_quantum, processes[current_idx].remaining_time);

        gantt.push_back({processes[current_idx].pid, current_time, current_time + exec_time});

        current_time += exec_time;
        processes[current_idx].remaining_time -= exec_time;

        if (processes[current_idx].remaining_time == 0) {
            processes[current_idx].end_time = current_time;
            processes[current_idx].completed = true;
            completed++;
        } else {
            // Still not finished, add back to ready_queue
            ready_queue.push_back(current_idx);
        }

        last_pid = processes[current_idx].pid;
    }

    printResults(processes, gantt);
    return processes;
}

// Compare all algorithms
void compareAll(vector<Process> original_processes) {
    vector<Process> processes;
    map<string, vector<float>> results;

    // 1. FCFS
    processes = original_processes;
    cout << "\n--- FCFS Scheduling ---\n";
    processes = FCFS(processes);

    float avg_response = 0, avg_waiting = 0, avg_turnaround = 0;
    for (auto &p : processes) {
        avg_response += p.response_time;
        avg_waiting += p.waiting_time;
        avg_turnaround += p.turnaround_time;
    }
    results["FCFS"] = {avg_response / processes.size(), avg_waiting / processes.size(), avg_turnaround / processes.size()};

    // 2. Non-preemptive SJF
    processes = original_processes;
    cout << "\n--- Non-preemptive SJF Scheduling ---\n";
    processes = SJF_NonPreemptive(processes);
    avg_response = avg_waiting = avg_turnaround = 0;
    for (auto &p : processes) {
        avg_response += p.response_time;
        avg_waiting += p.waiting_time;
        avg_turnaround += p.turnaround_time;
    }
    results["SJF NonPreemptive"] = {avg_response / processes.size(), avg_waiting / processes.size(), avg_turnaround / processes.size()};

    // 3. Preemptive SJF
    processes = original_processes;
    cout << "\n--- Preemptive SJF Scheduling ---\n";
    processes = SJF_Preemptive(processes);
    avg_response = avg_waiting = avg_turnaround = 0;
    for (auto &p : processes) {
        avg_response += p.response_time;
        avg_waiting += p.waiting_time;
        avg_turnaround += p.turnaround_time;
    }
    results["SJF Preemptive"] = {avg_response / processes.size(), avg_waiting / processes.size(), avg_turnaround / processes.size()};

    // 4. Non-preemptive Priority
    processes = original_processes;
    cout << "\n--- Non-preemptive Priority Scheduling ---\n";
    processes = Priority_NonPreemptive(processes);
    avg_response = avg_waiting = avg_turnaround = 0;
    for (auto &p : processes) {
        avg_response += p.response_time;
        avg_waiting += p.waiting_time;
        avg_turnaround += p.turnaround_time;
    }
    results["Priority NonPreemptive"] = {avg_response / processes.size(), avg_waiting / processes.size(), avg_turnaround / processes.size()};

    // 5. Preemptive Priority
    processes = original_processes;
    cout << "\n--- Preemptive Priority Scheduling ---\n";
    processes = Priority_Preemptive(processes);
    avg_response = avg_waiting = avg_turnaround = 0;
    for (auto &p : processes) {
        avg_response += p.response_time;
        avg_waiting += p.waiting_time;
        avg_turnaround += p.turnaround_time;
    }
    results["Priority Preemptive"] = {avg_response / processes.size(), avg_waiting / processes.size(), avg_turnaround / processes.size()};

    // 6. Round Robin
    processes = original_processes;
    int quantum;
    cout << "\nEnter time quantum for Round Robin and Adaptive Priority Round Robin: ";
    cin >> quantum;

    cout << "\n--- Round Robin Scheduling ---\n";
    processes = RoundRobin(processes, quantum);
    avg_response = avg_waiting = avg_turnaround = 0;
    for (auto &p : processes) {
        avg_response += p.response_time;
        avg_waiting += p.waiting_time;
        avg_turnaround += p.turnaround_time;
    }
    results["Round Robin"] = {avg_response / processes.size(), avg_waiting / processes.size(), avg_turnaround / processes.size()};

    // 7. Adaptive Priority Round Robin
    processes = original_processes;
    cout << "\n--- Adaptive Priority Round Robin Scheduling ---\n";
    processes = AdaptivePriorityRoundRobin(processes, quantum);
    avg_response = avg_waiting = avg_turnaround = 0;
    for (auto &p : processes) {
        avg_response += p.response_time;
        avg_waiting += p.waiting_time;
        avg_turnaround += p.turnaround_time;
    }
    results["Adaptive Priority RR"] = {avg_response / processes.size(), avg_waiting / processes.size(), avg_turnaround / processes.size()};

    cout << "\nSummary of Average Metrics (Response, Waiting, Turnaround):\n";
    for (auto &[algo, vals] : results) {
        cout << algo << ": Response Time=" << vals[0]
             << ", Waiting Time=" << vals[1]
             << ", Turnaround Time=" << vals[2] << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<Process> processes(n);

    cout << "Enter Arrival Time, Burst Time, Priority for each process:\n";
    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        cin >> processes[i].arrival_time >> processes[i].burst_time >> processes[i].priority;
        processes[i].remaining_time = processes[i].burst_time;
    }

    cout << "Choose Scheduling Algorithm:\n";
    cout << "1. First Come First Serve (FCFS)\n";
    cout << "2. Non-Preemptive Shortest Job First (SJF)\n";
    cout << "3. Preemptive Shortest Job First (SJF)\n";
    cout << "4. Non-Preemptive Priority\n";
    cout << "5. Preemptive Priority\n";
    cout << "6. Round Robin\n";
    cout << "7. Adaptive Priority Round Robin\n";
    cout << "8. Compare all\n";

    int choice;
    cin >> choice;

    switch (choice) {
        case 1:
            FCFS(processes);
            break;
        case 2:
            SJF_NonPreemptive(processes);
            break;
        case 3:
            SJF_Preemptive(processes);
            break;
        case 4:
            Priority_NonPreemptive(processes);
            break;
        case 5:
            Priority_Preemptive(processes);
            break;
        case 6: {
            int quantum;
            cout << "Enter time quantum: ";
            cin >> quantum;
            RoundRobin(processes, quantum);
            break;
        }
        case 7: {
            int quantum;
            cout << "Enter time quantum: ";
            cin >> quantum;
            AdaptivePriorityRoundRobin(processes, quantum);
            break;
        }
        case 8:
            compareAll(processes);
            break;
        default:
            cout << "Invalid choice!" << endl;
    }

    return 0;
}
