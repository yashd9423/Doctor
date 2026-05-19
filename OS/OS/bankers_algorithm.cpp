/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    BANKER'S SAFETY ALGORITHM
 *    Simulates safe allocation checks to verify if new process requests
 *    can be fulfilled without deadlock.
 * ==============================================================================
 */

// 23. Write a program to implement Banker’s algorithm.

#include <stdio.h>

int main() {
    int n, m;
    int alloc[10][10], max[10][10], avail[10];
    int need[10][10], finish[10], safe_seq[10], work[10];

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

    printf("\nEnter Max Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Process %d: ", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("\nEnter Available Resources:\n");
    for (int i = 0; i < m; i++) {
        scanf("%d", &avail[i]);
    }

    // 2. Calculate the Need Matrix (Need = Max - Allocation)
    printf("\n--- Calculated Need Matrix ---\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }

    // 3. Initialize Banker's Algorithm Variables
    for (int i = 0; i < n; i++) {
        finish[i] = 0; // 0 means false (not finished)
    }
    for (int i = 0; i < m; i++) {
        work[i] = avail[i]; // Work starts as the currently available resources
    }

    // 4. Execute Banker's Algorithm Core Logic
    int count = 0; // Tracks how many processes have successfully finished
    
    while (count < n) {
        int found_process_this_round = 0;

        for (int i = 0; i < n; i++) {
            // Check if process is not finished yet
            if (finish[i] == 0) {
                int can_allocate = 1;

                // Check if its needs can be met with current Work resources
                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        can_allocate = 0;
                        break;
                    }
                }

                // If needs can be met, allocate, finish, and release resources
                if (can_allocate == 1) {
                    for (int j = 0; j < m; j++) {
                        work[j] += alloc[i][j]; // Releasing resources back to Work
                    }
                    safe_seq[count++] = i; // Add to safe sequence
                    finish[i] = 1;         // Mark process as finished
                    found_process_this_round = 1;
                }
            }
        }

        // If we looped through all processes and couldn't find a single one to execute
        if (found_process_this_round == 0) {
            printf("\nSYSTEM IS IN AN UNSAFE STATE! DEADLOCK DETECTED.\n");
            return 0; // Exit the program
        }
    }

    // 5. If the loop completes successfully, print the Safe Sequence
    printf("\nSYSTEM IS IN A SAFE STATE.\nSafe Sequence: ");
    for (int i = 0; i < n; i++) {
        printf("P%d ", safe_seq[i]);
        if (i != n - 1) printf("-> ");
    }
    printf("\n");

    return 0;
}