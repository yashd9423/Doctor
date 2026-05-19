/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    DISK SCHEDULING: FCFS vs. SCAN
 *    Optimizes disk arm cylinder movements by contrasting arrival order with sweeping.
 * ==============================================================================
 */

// 45. Write a C program to find the average seek time using following disk scheduling algorithms : FCFS , SCAN

#include <stdio.h>
#include <stdlib.h> // Required for the abs() function

// Algorithm A: First-Come, First-Serve (FCFS)
void calculateFCFS(int req[], int n, int head) {
    int total_seek = 0;
    int current_head = head;
    
    printf("\n--- FCFS Disk Scheduling ---\n");
    printf("Head Sequence: %d", current_head);
    
    for (int i = 0; i < n; i++) {
        // Seek time is the absolute difference between current head and request
        total_seek += abs(current_head - req[i]);
        current_head = req[i];
        printf(" -> %d", current_head);
    }
    
    printf("\nTotal Seek Time: %d\n", total_seek);
    printf("Average Seek Time: %.2f\n", (float)total_seek / n);
}

// Algorithm B: SCAN (Elevator Algorithm)
void calculateSCAN(int req[], int n, int head, int max_cylinders, int direction) {
    int total_seek = 0;
    int current_head = head;
    int max_track = max_cylinders - 1; // E.g., 200 cylinders means tracks 0 to 199
    
    // Create a copy of the request array to sort
    int sorted[100];
    for (int i = 0; i < n; i++) {
        sorted[i] = req[i];
    }
    
    // Bubble sort the requests
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (sorted[j] > sorted[j + 1]) {
                int temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    
    // Find the split point (first request greater than or equal to initial head)
    int split = 0;
    while (split < n && sorted[split] < head) {
        split++;
    }
    
    printf("\n--- SCAN Disk Scheduling ---\n");
    printf("Head Sequence: %d", current_head);
    
    if (direction == 1) { 
        // 1. Move Towards Larger Tracks (Right/Up)
        for (int i = split; i < n; i++) {
            total_seek += abs(current_head - sorted[i]);
            current_head = sorted[i];
            printf(" -> %d", current_head);
        }
        
        // Go to the extreme end of the disk
        if (current_head != max_track) {
            total_seek += abs(current_head - max_track);
            current_head = max_track;
            printf(" -> %d", current_head);
        }
        
        // Reverse direction and process remaining smaller tracks
        for (int i = split - 1; i >= 0; i--) {
            total_seek += abs(current_head - sorted[i]);
            current_head = sorted[i];
            printf(" -> %d", current_head);
        }
    } 
    else { 
        // 2. Move Towards Smaller Tracks (Left/Down)
        for (int i = split - 1; i >= 0; i--) {
            total_seek += abs(current_head - sorted[i]);
            current_head = sorted[i];
            printf(" -> %d", current_head);
        }
        
        // Go to track 0
        if (current_head != 0) {
            total_seek += abs(current_head - 0);
            current_head = 0;
            printf(" -> %d", current_head);
        }
        
        // Reverse direction and process remaining larger tracks
        for (int i = split; i < n; i++) {
            total_seek += abs(current_head - sorted[i]);
            current_head = sorted[i];
            printf(" -> %d", current_head);
        }
    }
    
    printf("\nTotal Seek Time: %d\n", total_seek);
    printf("Average Seek Time: %.2f\n", (float)total_seek / n);
}

int main() {
    int n, head, max_cylinders, choice, direction;
    int req[100];
    
    printf("Enter the total number of cylinders on the disk (e.g., 200): ");
    scanf("%d", &max_cylinders);
    
    printf("Enter initial position of the read/write head: ");
    scanf("%d", &head);
    
    printf("Enter number of requests in the queue: ");
    scanf("%d", &n);
    
    printf("Enter the request queue (separated by spaces):\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }
    
    do {
        printf("\nDisk Scheduling Algorithms\n");
        printf("1) First-Come, First-Serve (FCFS)\n");
        printf("2) SCAN (Move towards Larger tracks first)\n");
        printf("3) SCAN (Move towards Smaller tracks first)\n");
        printf("4) Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            calculateFCFS(req, n, head);
        } 
        else if (choice == 2) {
            calculateSCAN(req, n, head, max_cylinders, 1);
        } 
        else if (choice == 3) {
            calculateSCAN(req, n, head, max_cylinders, 0);
        } 
        else if (choice == 4) {
            printf("Exiting program.\n");
        } 
        else {
            printf("Invalid choice. Try again.\n");
        }
        
    } while (choice != 4);
    
    return 0;
}