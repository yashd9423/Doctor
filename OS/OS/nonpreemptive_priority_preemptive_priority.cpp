/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    CPU SCHEDULING: Priority Scheduling (Non-Preemptive vs. Preemptive)
 *    Compares non-preemptive priority execution with preemptive priority schedules.
 * ==============================================================================
 */

// 11. Draw the Gantt charts and write a C program to compute the finish time, turnaround time and waiting time for the following algorithms: a. Priority scheduling b. Priority scheduling (Preemptive)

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
#### **A. Non-Preemptive Priority Scheduling**
CPU is allocated to the highest priority process (lowest number rank). FCFS breaks ties.

* **At t=0**: Only P0 is in queue. It runs to completion till t=5.
* **At t=5**: P2 has highest priority (Pri 1). It runs to completion till t=13.
* **At t=13**: P1 has highest priority (Pri 2). It runs to completion till t=16.
* **At t=16**: P3 runs to completion till t=22.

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
    int pid, arrival, burst, remaining_burst, completion, turnaround, waiting, response, finished, priority;
};

// Pointer used for 'n' since C does not support reference variables (int &n)
void get_input_priority(struct Process p[], int *n) {
    printf("\nEnter number of processes: ");
    scanf("%d", n);
    for (int i = 0; i < *n; i++) {
        p[i].pid = i + 1;
        p[i].finished = 0;
        
        printf("Process %d: Enter Arrival Time, Burst Time, and Priority: ", p[i].pid);
        scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
        
        p[i].remaining_burst = p[i].burst;
    }
}

void print_results(struct Process p[], int n) {
    float total_waiting = 0, total_turnaround = 0, total_response = 0;
    
    printf("\nPID\tArrival\tBurst\tPriority\tCompletion\tTurnaround\tWaiting\n");
    for (int i = 0; i < n; i++) {
        total_turnaround += p[i].turnaround;
        total_waiting += p[i].waiting;
        total_response += p[i].response;
        
        printf("%d\t%d\t%d\t%d\t\t%d\t\t%d\t\t%d\n", 
               p[i].pid, p[i].arrival, p[i].burst, p[i].priority, 
               p[i].completion, p[i].turnaround, p[i].waiting);
    }
    
    printf("\nAverage Turnaround Time: %.2f\n", total_turnaround / n);
    printf("Average Waiting Time: %.2f\n", total_waiting / n);
}

// Algorithm A: Non-Preemptive Priority
void calculateNonPreemptivePriority(struct Process p[], int n) {
    int current_time = 0, completed = 0;
    
    while (completed != n) {
        int min_idx = -1;
        int highest_priority = 999999; // Assuming lower number = higher priority

        // Find the arrived process with the highest priority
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
            // Process gets the CPU and runs to completion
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
        int highest_priority = 999999; // Assuming lower number = higher priority

        // Find the arrived process with the highest priority at this exact microsecond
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
            // If it's the very first time this process is getting the CPU, record response time
            if (p[min_idx].remaining_burst == p[min_idx].burst) {
                p[min_idx].response = current_time - p[min_idx].arrival;
            }
            
            // Execute for 1 unit of time (Preemptive)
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

int main() {
    int choice, n;
    struct Process p[100];
    
    do {
        printf("\nCPU Scheduling Algorithms\n");
        printf("1) Priority Scheduling (Non-Preemptive)\n");
        printf("2) Priority Scheduling (Preemptive)\n");
        printf("3) Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            get_input_priority(p, &n);
            calculateNonPreemptivePriority(p, n);
            printf("\n--- Non-Preemptive Priority Results ---");
            print_results(p, n);
        }
        else if (choice == 2) {
            get_input_priority(p, &n);
            calculatePreemptivePriority(p, n);
            printf("\n--- Preemptive Priority Results ---");
            print_results(p, n);
        }
        else if (choice == 3) {
            printf("Exiting program.\n");
        }
        else {
            printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 3);

    return 0;
}