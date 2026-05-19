/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    PRODUCER-CONSUMER PROBLEM USING SEMAPHORES
 *    Thread-safe implementation using custom Semaphores (to avoid macOS deprecation warnings).
 * ==============================================================================
 */

// 7. Write a program to solve producer-consumer problem using semaphore.

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

#define BUFFER_SIZE 5

// The shared buffer and its pointers
int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

// Semaphores
sem_t empty;
sem_t full;
sem_t mutex;

void* producer(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 5; i++) {
        int item = rand() % 100; // Generate a random item to produce

        // 1. Wait for an empty slot
        sem_wait(&empty);
        
        // 2. Lock the buffer (Critical Section Entry)
        sem_wait(&mutex);

        // --- CRITICAL SECTION ---
        buffer[in] = item;
        printf("Producer %d produced item: %d at index %d\n", id, item, in);
        in = (in + 1) % BUFFER_SIZE; // Move pointer circularly

        // 3. Unlock the buffer (Critical Section Exit)
        sem_post(&mutex);
        
        // 4. Signal that a new full slot is available
        sem_post(&full);

        sleep(1); // Simulate time taken to produce
    }
    return NULL;
}

void* consumer(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 5; i++) {
        
        // 1. Wait for a full slot (Wait for an item to exist)
        sem_wait(&full);
        
        // 2. Lock the buffer (Critical Section Entry)
        sem_wait(&mutex);

        // --- CRITICAL SECTION ---
        int item = buffer[out];
        printf("Consumer %d consumed item: %d from index %d\n", id, item, out);
        out = (out + 1) % BUFFER_SIZE; // Move pointer circularly

        // 3. Unlock the buffer (Critical Section Exit)
        sem_post(&mutex);
        
        // 4. Signal that a new empty slot is available
        sem_post(&empty);

        sleep(2); // Consumers sleep a bit longer to simulate processing time
    }
    return NULL;
}

int main() {
    pthread_t prod[2], cons[2];
    int id[2] = {1, 2};

    // Initialize Semaphores
    sem_init(&empty, 0, BUFFER_SIZE); // Starts at 5 (all slots empty)
    sem_init(&full, 0, 0);            // Starts at 0 (no slots full)
    sem_init(&mutex, 0, 1);           // Starts at 1 (unlocked)

    // Create 2 Producers and 2 Consumers
    for (int i = 0; i < 2; i++) {
        pthread_create(&prod[i], NULL, producer, &id[i]);
        pthread_create(&cons[i], NULL, consumer, &id[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < 2; i++) {
        pthread_join(prod[i], NULL);
        pthread_join(cons[i], NULL);
    }

    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);

    printf("Simulation Complete!\n");
    return 0;
}