/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    CPU SCHEDULING: FCFS vs. Round Robin (TQ = 2)
 *    Compares non-preemptive arrival order (FCFS) with time-sliced preemptive 
 *    execution (Round Robin) with a time slice of 2 units.
 * ==============================================================================
 */

// 10. Draw the Gantt charts and write a C program to compute the finish time, turnaround time and waiting time for the following algorithms: a. First come First serve b. Round- Robin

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
#### **A. First-Come, First-Served (FCFS) Scheduling**
Non-preemptive algorithm that processes jobs sequentially by their arrival times.

* **At t=0**: P0 arrives first and occupies the CPU. It runs to completion till t=5.
* **At t=5**: P1 runs to completion till t=8.
* **At t=8**: P2 runs to completion till t=16.
* **At t=16**: P3 runs to completion till t=22.

**Gantt Chart:**
```text
+------+---+--------+------+
|  P0  | P1|   P2   |  P3  |
+------+---+--------+------+
0      5   8        16     22
```

**Metrics Table:**
* **P0**: FT = 5 | TAT = 5 - 0 = 5 | WT = 5 - 5 = 0
* **P1**: FT = 8 | TAT = 8 - 1 = 7 | WT = 7 - 3 = 4
* **P2**: FT = 16 | TAT = 16 - 2 = 14 | WT = 14 - 8 = 6
* **P3**: FT = 22 | TAT = 22 - 3 = 19 | WT = 19 - 6 = 13
* **Average TAT** = (5 + 7 + 14 + 19) / 4 = 11.25
* **Average WT** = (0 + 4 + 6 + 13) / 4 = 5.75

---
#### **B. Round Robin (Time Quantum = 2) Scheduling**
Preemptive scheduling sharing CPU time-slices equally among active ready-queue elements.

* **At t=0**: P0 runs. Preempted at t=2 (remaining BT = 3). Ready Queue: [P1, P2, P0].
* **At t=2**: P1 runs. Preempted at t=4 (remaining BT = 1). Ready Queue: [P2, P0, P3, P1].
* **At t=4**: P2 runs. Preempted at t=6 (remaining BT = 6). Ready Queue: [P0, P3, P1, P2].
* **At t=6**: P0 runs. Preempted at t=8 (remaining BT = 1). Ready Queue: [P3, P1, P2, P0].
* **At t=8**: P3 runs. Preempted at t=10 (remaining BT = 4). Ready Queue: [P1, P2, P0, P3].
* **At t=10**: P1 runs for last 1 unit. Completes at t=11 (FT = 11). Ready Queue: [P2, P0, P3].
* **At t=11**: P2 runs. Preempted at t=13 (remaining BT = 4). Ready Queue: [P0, P3, P2].
* **At t=13**: P0 runs for last 1 unit. Completes at t=14 (FT = 14). Ready Queue: [P3, P2].
* **At t=14**: P3 runs. Preempted at t=16 (remaining BT = 2). Ready Queue: [P2, P3].
* **At t=16**: P2 runs. Preempted at t=18 (remaining BT = 2). Ready Queue: [P3, P2].
* **At t=18**: P3 runs. Completes at t=20 (FT = 20). Ready Queue: [P2].
* **At t=20**: P2 runs. Completes at t=22 (FT = 22).

**Gantt Chart:**
```text
+----+----+----+----+----+----+----+----+----+----+----+----+
| P0 | P1 | P2 | P0 | P3 | P1 | P2 | P0 | P3 | P2 | P3 | P2 |
+----+----+----+----+----+----+----+----+----+----+----+----+
0    2    4    6    8    10   11   13   14   16   18   20   22
```

**Metrics Table:**
* **P0**: FT = 14 | TAT = 14 - 0 = 14 | WT = 14 - 5 = 9
* **P1**: FT = 11 | TAT = 11 - 1 = 10 | WT = 10 - 3 = 7
* **P2**: FT = 22 | TAT = 22 - 2 = 20 | WT = 20 - 8 = 12
* **P3**: FT = 20 | TAT = 20 - 3 = 17 | WT = 17 - 6 = 11
* **Average TAT** = (14 + 10 + 20 + 17) / 4 = 15.25
* **Average WT** = (9 + 7 + 12 + 11) / 4 = 9.75
*/

// Part 2: Simulation C++ Program
#include <stdio.h>

// Struct definition with no typedef
struct Process {
    int pid, arrival, burst, remaining_burst, completion, turnaround, waiting, response, finished, priority;
};

// Pointer used for 'n' since C does not support reference variables (int &n)
void get_input(struct Process p[], int *n) {
    printf("\nEnter number of processes: ");
    scanf("%d", n);
    for (int i = 0; i < *n; i++) {
        p[i].pid = i + 1;
        p[i].finished = 0;
        
        printf("Process %d: Enter Arrival Time and Burst Time: ", p[i].pid);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        
        p[i].remaining_burst = p[i].burst;
    }
}

void print_results(struct Process p[], int n) {
    float total_waiting = 0, total_turnaround = 0, total_response = 0;
    
    printf("\nPID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\tResponse\n");
    for (int i = 0; i < n; i++) {
        total_turnaround += p[i].turnaround;
        total_waiting += p[i].waiting;
        total_response += p[i].response;
        
        printf("%d\t%d\t%d\t%d\t\t%d\t\t%d\t%d\n", 
               p[i].pid, p[i].arrival, p[i].burst, p[i].completion, 
               p[i].turnaround, p[i].waiting, p[i].response);
    }
    
    printf("\nAverage Turnaround Time: %.2f\n", total_turnaround / n);
    printf("Average Waiting Time: %.2f\n", total_waiting / n);
    printf("Average Response Time: %.2f\n", total_response / n);
}

void calculateFCFS(struct Process p[], int n) {
    int current_time = 0;
    for (int i = 0; i < n; i++) {
        // If CPU is idle, fast forward to the arrival of the next process
        if (current_time < p[i].arrival) {
            current_time = p[i].arrival;
        }
        p[i].response = current_time - p[i].arrival;
        current_time += p[i].burst;
        p[i].completion = current_time;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }
}

void calculateRoundRobin(struct Process p[], int n) {
    int time_quantum;
    printf("Enter Time Quantum: ");
    scanf("%d", &time_quantum);
    
    int in_queue[100];
    for (int i = 0; i < n; i++) {
        in_queue[i] = 0;
    }

    int current_time = 0, completed = 0;
    int queue[1000], front = 0, back = 0; // Simple array-based queue

    while (completed != n) {
        // Add newly arrived processes to the queue
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= current_time && p[i].finished == 0 && in_queue[i] == 0) {
                queue[back++] = i;
                in_queue[i] = 1;
            }
        }

        if (front == back) {
            // Queue is empty, CPU is idle, advance time
            current_time++;
        }
        else {
            int idx = queue[front++]; // Dequeue the first process
            
            // Record response time if it's the first time running
            if (p[idx].remaining_burst == p[idx].burst) {
                p[idx].response = current_time - p[idx].arrival;
            }

            int run_time;
            if (p[idx].remaining_burst > time_quantum) {
                run_time = time_quantum;
            }
            else {
                run_time = p[idx].remaining_burst;
            }

            current_time += run_time;
            p[idx].remaining_burst -= run_time;

            // Check if any NEW processes arrived while this process was running
            for (int i = 0; i < n; i++) {
                if (p[i].arrival <= current_time && p[i].finished == 0 && in_queue[i] == 0) {
                    queue[back++] = i;
                    in_queue[i] = 1;
                }
            }
            
            // Requeue the current process if it still has burst time left
            if (p[idx].remaining_burst > 0) {
                queue[back++] = idx;
            }
            else {
                // Process is finished
                p[idx].completion = current_time;
                p[idx].turnaround = p[idx].completion - p[idx].arrival;
                p[idx].waiting = p[idx].turnaround - p[idx].burst;
                p[idx].finished = 1;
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
        printf("1) First Come First Serve (FCFS)\n");
        printf("2) Round Robin\n");
        printf("3) Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            get_input(p, &n);
            
            // Sort by arrival time for FCFS (simple bubble sort)
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (p[j].arrival > p[j + 1].arrival) {
                        struct Process temp = p[j];
                        p[j] = p[j + 1];
                        p[j + 1] = temp;
                    }
                }
            }
            
            calculateFCFS(p, n);
            print_results(p, n);
        }
        else if (choice == 2) {
            get_input(p, &n);
            
            // Sort by arrival time initially for RR queueing
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (p[j].arrival > p[j + 1].arrival) {
                        struct Process temp = p[j];
                        p[j] = p[j + 1];
                        p[j + 1] = temp;
                    }
                }
            }
            
            calculateRoundRobin(p, n);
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