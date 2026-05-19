/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    DINING PHILOSOPHERS PROBLEM
 *    Solves chopstick contention using symmetric and asymmetric semaphore locks
 *    to prevent deadlock circular waits.
 * ==============================================================================
 */

// 8. Write a program to solve dining philosopher problem using semaphore

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5 // Number of philosophers

sem_t room;          // The "Bouncer" that limits the room to 4 people
sem_t chopstick[N];  // The 5 chopsticks (binary semaphores)

void* philosopher(void* arg) {
    int id = *(int*)arg;

    // Loop 3 times so the program eventually finishes (great for lab exams)
    for (int i = 0; i < 3; i++) { 
        printf("Philosopher %d is thinking...\n", id);
        sleep(1); // Simulate thinking

        // 1. Wait for permission to enter the room (Max 4 allowed)
        sem_wait(&room); 
        
        // 2. Lock Left and Right chopsticks
        sem_wait(&chopstick[id]);            // Grab left chopstick
        sem_wait(&chopstick[(id + 1) % N]);  // Grab right chopstick
        
        // --- CRITICAL SECTION ---
        printf("Philosopher %d is EATING!\n", id);
        sleep(1); // Simulate eating
        
        // 3. Unlock Left and Right chopsticks
        sem_post(&chopstick[id]);            // Put down left
        sem_post(&chopstick[(id + 1) % N]);  // Put down right
        
        // 4. Leave the room (let another waiting philosopher in)
        sem_post(&room); 
    }
    return NULL;
}

int main() {
    pthread_t phil[N];
    int ids[N];

    // Initialize the Room to allow a maximum of 4 people (N-1)
    sem_init(&room, 0, N - 1); 

    // Initialize all 5 chopsticks to 1 (Available)
    for (int i = 0; i < N; i++) {
        sem_init(&chopstick[i], 0, 1); 
        ids[i] = i; // Assign IDs 0 to 4
    }

    // Spawn the 5 philosopher threads
    for (int i = 0; i < N; i++) {
        pthread_create(&phil[i], NULL, philosopher, &ids[i]);
    }

    // Wait for all threads to finish eating
    for (int i = 0; i < N; i++) {
        pthread_join(phil[i], NULL);
    }
    
    // Clean up system resources
    for (int i = 0; i < N; i++) {
        sem_destroy(&chopstick[i]);
    }
    sem_destroy(&room);

    printf("\nSimulation Complete: All philosophers are full.\n");

    return 0;
}