/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    DISK SCHEDULING: SSTF vs. C-SCAN
 *    Compares Shortest Seek Time First (greedy nearest) with Circular SCAN sweep.
 * ==============================================================================
 */

// 46. Write a C program to find the average seek time using following disk scheduling algorithms : SSTF , C-SCAN

#include <stdio.h>
#include <stdlib.h> // Required for the abs() function

// Algorithm A: Shortest Seek Time First (SSTF)
void calculateSSTF(int req[], int n, int head) {
    int total_seek = 0;
    int current_head = head;
    int visited[100]; // Array to keep track of serviced requests
    
    // Initialize visited array to 0 (false)
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
    
    printf("\n--- SSTF Disk Scheduling ---\n");
    printf("Head Sequence: %d", current_head);
    
    for (int i = 0; i < n; i++) {
        int min_seek = 999999;
        int min_idx = -1;
        
        // Find the unvisited request with the shortest seek time from current head
        for (int j = 0; j < n; j++) {
            if (visited[j] == 0) {
                int distance = abs(current_head - req[j]);
                if (distance < min_seek) {
                    min_seek = distance;
                    min_idx = j;
                }
            }
        }
        
        // Mark as visited and move the head
        visited[min_idx] = 1;
        total_seek += min_seek;
        current_head = req[min_idx];
        
        printf(" -> %d", current_head);
    }
    
    printf("\nTotal Seek Time: %d\n", total_seek);
    printf("Average Seek Time: %.2f\n", (float)total_seek / n);
}

// Algorithm B: C-SCAN (Circular SCAN)
void calculateCSCAN(int req[], int n, int head, int max_cylinders, int direction) {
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
    
    printf("\n--- C-SCAN Disk Scheduling ---\n");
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
        
        // If there are requests on the other side, jump to track 0 and continue
        if (split > 0) {
            total_seek += max_track; // The jump from max_track to 0 counts as seek time!
            current_head = 0;
            printf(" -> %d", current_head);
            
            for (int i = 0; i < split; i++) {
                total_seek += abs(current_head - sorted[i]);
                current_head = sorted[i];
                printf(" -> %d", current_head);
            }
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
        
        // If there are requests on the other side, jump to max_track and continue
        if (split < n) {
            total_seek += max_track; // The jump from 0 to max_track
            current_head = max_track;
            printf(" -> %d", current_head);
            
            // Note: C-SCAN moving downwards processes the highest numbers first after the jump
            for (int i = n - 1; i >= split; i--) {
                total_seek += abs(current_head - sorted[i]);
                current_head = sorted[i];
                printf(" -> %d", current_head);
            }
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
        printf("1) Shortest Seek Time First (SSTF)\n");
        printf("2) C-SCAN (Move towards Larger tracks first)\n");
        printf("3) C-SCAN (Move towards Smaller tracks first)\n");
        printf("4) Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            calculateSSTF(req, n, head);
        } 
        else if (choice == 2) {
            calculateCSCAN(req, n, head, max_cylinders, 1);
        } 
        else if (choice == 3) {
            calculateCSCAN(req, n, head, max_cylinders, 0);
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