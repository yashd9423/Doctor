/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    CPU SCHEDULING: SJF Non-Preemptive vs. Preemptive Priority
 *    Compares non-preemptive SJF with preemptive Priority scheduling.
 * ==============================================================================
 */

// 37. Draw the Gantt charts and compute the finish time, turnaround time and waiting time for the following algorithms: a. SJF Non-preemtive b. Priority (Preemptive)

/*
### Part 1: Analytical Calculations & Gantt Charts

#### **Given Dataset Table**

* **Execution Time** is treated as **Burst Time ($BT$)**.
* Lower priority numbers represent a higher priority ranking (**Priority 1 is the highest**, Priority 3 is the lowest).

| Process | Arrival Time ($AT$) | Burst Time ($BT$) | Priority |
| --- | --- | --- | --- |
| **P0** | 0 | 5 | 1 |
| **P1** | 1 | 3 | 2 |
| **P2** | 2 | 8 | 1 |
| **P3** | 3 | 6 | 3 |

---
#### **A. Non-Preemptive Shortest Job First (SJF) Scheduling**
CPU runs the shortest job in the ready queue to completion when the current job finishes.

* **At t=0**: Only P0 is ready. It runs to completion till t=5.
* **At t=5**: Queue contains P1 (BT=3), P3 (BT=6), P2 (BT=8). Shortest is P1. Runs to completion till t=8.
* **At t=8**: Queue contains P3 (BT=6), P2 (BT=8). Shortest is P3. Runs to completion till t=14.
* **At t=14**: P2 runs to completion till t=22.

**Gantt Chart:**
```text
+------+---+------+--------+
|  P0  | P1|  P3  |   P2   |
+------+---+------+--------+
0      5   8      14       22
```

**Metrics Table:**
* **P0**: FT = 5 | TAT = 5 - 0 = 5 | WT = 5 - 5 = 0
* **P1**: FT = 8 | TAT = 8 - 1 = 7 | WT = 7 - 3 = 4
* **P2**: FT = 22 | TAT = 22 - 2 = 20 | WT = 20 - 8 = 12
* **P3**: FT = 14 | TAT = 14 - 3 = 11 | WT = 11 - 6 = 5
* **Average TAT** = (5 + 7 + 20 + 11) / 4 = 10.75
* **Average WT** = (0 + 4 + 12 + 5) / 4 = 5.25

---
#### **B. Preemptive Priority Scheduling**
CPU is allocated to the highest priority process. Preemption occurs if a new arrival has higher priority.

* **At t=0**: P0 runs (Pri = 1).
* **At t=1**: P1 arrives (Pri = 2). P0 has higher priority (1 < 2), so P0 continues.
* **At t=2**: P2 arrives (Pri = 1). Since P2's priority is equal to P0's priority, P0 continues by FCFS tie breaker.
* **At t=3**: P3 arrives (Pri = 3). P0 continues.
* **At t=5**: P0 completes. Ready queue contains: P2 (Pri 1), P1 (Pri 2), P3 (Pri 3). P2 runs.
* **At t=5 to t=13**: P2 runs to completion.
* **At t=13 to t=16**: P1 runs to completion.
* **At t=16 to t=22**: P3 runs to completion.

**Gantt Chart:**
```text
+------+--------+---+------+
|  P0  |   P2   | P1|  P3  |
+------+--------+---+------+
0      5        13  16     22
```

**Metrics Table:**
* **P0**: FT = 5 | TAT = 5 - 0 = 5 | WT = 5 - 5 = 0
* **P1**: FT = 16 | TAT = 16 - 1 = 15 | WT = 15 - 3 = 12
* **P2**: FT = 13 | TAT = 13 - 2 = 11 | WT = 11 - 8 = 3
* **P3**: FT = 22 | TAT = 22 - 3 = 19 | WT = 19 - 6 = 13
* **Average TAT** = (5 + 15 + 11 + 19) / 4 = 12.50
* **Average WT** = (0 + 12 + 3 + 13) / 4 = 7.00
*/

// Part 2: Simulation C++ Program
#include <stdio.h>

// Struct definition with no typedef
struct Process {
    int pid, arrival, burst, remaining_burst, priority, completion, turnaround, waiting, response, finished;
};

// Pointer used for 'n' since C does not support reference variables (int &n)
void get_input(struct Process p[], int *n) {
    printf("\nEnter number of processes: ");
    scanf("%d", n);
    for (int i = 0; i < *n; i++) {
        p[i].pid = i + 1;
        p[i].finished = 0;
        
        // We collect priority here as well so it's ready for the Priority algorithm
        printf("Process %d - Enter Arrival Time, Burst Time, and Priority: ", p[i].pid);
        scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
        
        p[i].remaining_burst = p[i].burst;
    }
}

void print_results(struct Process p[], int n, int show_priority) {
    float total_waiting = 0, total_turnaround = 0;
    
    if (show_priority) {
        printf("\nPID\tArrival\tBurst\tPriority\tFinish\tTurnaround\tWaiting\n");
    } else {
        printf("\nPID\tArrival\tBurst\tFinish\tTurnaround\tWaiting\n");
    }
    
    for (int i = 0; i < n; i++) {
        total_turnaround += p[i].turnaround;
        total_waiting += p[i].waiting;
        
        if (show_priority) {
            printf("%d\t%d\t%d\t%d\t\t%d\t%d\t\t%d\n", 
                   p[i].pid, p[i].arrival, p[i].burst, p[i].priority, 
                   p[i].completion, p[i].turnaround, p[i].waiting);
        } else {
            printf("%d\t%d\t%d\t%d\t%d\t\t%d\n", 
                   p[i].pid, p[i].arrival, p[i].burst, p[i].completion, 
                   p[i].turnaround, p[i].waiting);
        }
    }
    
    printf("\nAverage Turnaround Time: %.2f\n", total_turnaround / n);
    printf("Average Waiting Time: %.2f\n", total_waiting / n);
}

// Algorithm A: Shortest Job First (Non-Preemptive)
void calculateNonPreemptiveSJF(struct Process p[], int n) {
    int current_time = 0, completed = 0;
    
    while (completed != n) {
        int min_idx = -1;
        int min_burst = 999999;
        
        for (int i = 0; i < n; i++) {
            // Check if process has arrived and is not yet finished
            if (p[i].arrival <= current_time && p[i].finished == 0) {
                if (p[i].burst < min_burst) {
                    min_burst = p[i].burst;
                    min_idx = i;
                }
                // Tie-breaker: If bursts are equal, pick the one that arrived earlier
                else if (p[i].burst == min_burst) {
                    if (p[i].arrival < p[min_idx].arrival) {
                        min_burst = p[i].burst;
                        min_idx = i;
                    }
                }
            }
        }
        
        if (min_idx == -1) {
            // CPU is idle because no processes have arrived yet
            current_time++;
        } else {
            // Process gets CPU and runs entirely to completion (Non-Preemptive)
            p[min_idx].response = current_time - p[min_idx].arrival;
            current_time += p[min_idx].burst;
            p[min_idx].completion = current_time;
            p[min_idx].turnaround = p[min_idx].completion - p[min_idx].arrival;
            p[min_idx].waiting = p[min_idx].turnaround - p[min_idx].burst;
            p[min_idx].finished = 1;
            completed++;
        }
    }
}

// Algorithm B: Preemptive Priority
void calculatePreemptivePriority(struct Process p[], int n) {
    int current_time = 0, completed = 0;
    
    while (completed != n) {
        int min_idx = -1;
        int highest_priority = 999999; // Remember: Lower number = Higher priority

        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= current_time && p[i].finished == 0) {
                if (p[i].priority < highest_priority) {
                    highest_priority = p[i].priority;
                    min_idx = i;
                }
                // Tie-breaker: If priorities are equal, pick the one that arrived first
                else if (p[i].priority == highest_priority) {
                    if (p[i].arrival < p[min_idx].arrival) {
                        highest_priority = p[i].priority;
                        min_idx = i;
                    }
                }
            }
        }

        if (min_idx == -1) {
            // CPU is idle, advance time
            current_time++;
        } else {
            // If it's the very first time this process gets the CPU, record response time
            if (p[min_idx].remaining_burst == p[min_idx].burst) {
                p[min_idx].response = current_time - p[min_idx].arrival;
            }
            
            // Execute for exactly 1 unit of time (Preemptive)
            p[min_idx].remaining_burst--;
            current_time++;
            
            // Check if process has finished
            if (p[min_idx].remaining_burst == 0) {
                p[min_idx].completion = current_time;
                p[min_idx].turnaround = p[min_idx].completion - p[min_idx].arrival;
                p[min_idx].waiting = p[min_idx].turnaround - p[min_idx].burst;
                p[min_idx].finished = 1;
                completed++;
            }
        }
    }
}

// Resets flags so we can run multiple algorithms on the same data
void reset_processes(struct Process p[], int n) {
    for (int i = 0; i < n; i++) {
        p[i].finished = 0;
        p[i].remaining_burst = p[i].burst;
    }
}

int main() {
    int choice, n = 0;
    struct Process p[100];
    int data_entered = 0;
    
    do {
        printf("\nCPU Scheduling Algorithms\n");
        printf("1) Enter Process Data (Arrival, Burst, Priority)\n");
        printf("2) Shortest Job First (Non-Preemptive)\n");
        printf("3) Priority Scheduling (Preemptive)\n");
        printf("4) Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            get_input(p, &n);
            data_entered = 1;
        }
        else if (choice == 2) {
            if (data_entered) {
                reset_processes(p, n);
                calculateNonPreemptiveSJF(p, n);
                printf("\n--- SJF (Non-Preemptive) Results ---");
                print_results(p, n, 0); // 0 = Don't show priority column
            } else {
                printf("Please enter process data first (Option 1)!\n");
            }
        }
        else if (choice == 3) {
            if (data_entered) {
                reset_processes(p, n);
                calculatePreemptivePriority(p, n);
                printf("\n--- Priority (Preemptive) Results ---");
                print_results(p, n, 1); // 1 = Show priority column
            } else {
                printf("Please enter process data first (Option 1)!\n");
            }
        }
        else if (choice == 4) {
            printf("Exiting program.\n");
        }
        else {
            printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 4);

    return 0;
}