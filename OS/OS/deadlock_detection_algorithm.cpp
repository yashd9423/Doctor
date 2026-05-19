/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    DEADLOCK DETECTION ALGORITHM
 *    Scans allocation and request matrices to identify cycles of blocked tasks.
 * ==============================================================================
 */

// 44. Write a program to implement deadlock detection algorithm.

#include <stdio.h>

int main() {
    int n, m;
    int alloc[10][10], req[10][10], avail[10];
    int finish[10], work[10];

    // 1. Get Inputs from User
    printf("Enter number of processes (Max 10): ");
    scanf("%d", &n);
    printf("Enter number of resource types (Max 10): ");
    scanf("%d", &m);

    printf("\nEnter Allocation Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Process %d: ", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("\nEnter Request Matrix (Current Requests):\n");
    for (int i = 0; i < n; i++) {
        printf("Process %d: ", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &req[i][j]);
        }
    }

    printf("\nEnter Available Resources:\n");
    for (int i = 0; i < m; i++) {
        scanf("%d", &avail[i]);
    }

    // 2. Initialize Work and Finish arrays
    for (int i = 0; i < m; i++) {
        work[i] = avail[i];
    }
    
    for (int i = 0; i < n; i++) {
        int has_allocation = 0;
        for (int j = 0; j < m; j++) {
            if (alloc[i][j] != 0) {
                has_allocation = 1;
                break;
            }
        }
        
        // If a process holds absolutely no resources, it cannot be part of a deadlock
        if (has_allocation == 0) {
            finish[i] = 1; 
        } else {
            finish[i] = 0; 
        }
    }

    // 3. Execute Deadlock Detection Core Logic
    int found_process_this_round;
    
    do {
        found_process_this_round = 0;
        
        for (int i = 0; i < n; i++) {
            // Check if process is not finished
            if (finish[i] == 0) {
                int can_finish = 1;

                // Check if its current Requests can be met with current Work resources
                for (int j = 0; j < m; j++) {
                    if (req[i][j] > work[j]) {
                        can_finish = 0;
                        break;
                    }
                }

                // If requests can be met, allocate, finish, and release resources
                if (can_finish == 1) {
                    for (int j = 0; j < m; j++) {
                        work[j] += alloc[i][j]; // Releasing resources back to Work
                    }
                    finish[i] = 1;         // Mark process as finished
                    found_process_this_round = 1; // Flag that we made progress
                }
            }
        }
        // Keep looping as long as we are finding processes that can finish
    } while (found_process_this_round != 0);

    // 4. Check results to see if any processes are deadlocked
    int is_deadlocked = 0;
    for (int i = 0; i < n; i++) {
        if (finish[i] == 0) {
            is_deadlocked = 1;
            break;
        }
    }

    if (is_deadlocked == 1) {
        printf("\nSYSTEM IS IN A DEADLOCK STATE!\n");
        printf("Deadlocked Processes: ");
        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                printf("P%d ", i);
            }
        }
        printf("\n");
    } else {
        printf("\nSYSTEM IS NOT IN DEADLOCK. All requests can be granted.\n");
    }

    return 0;
}