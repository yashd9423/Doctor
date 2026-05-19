/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    PRODUCER-CONSUMER PROBLEM USING MUTEX
 *    Coordinates queue accesses using condition variable buffers.
 * ==============================================================================
 */

// 22. Write a program to solve producer-consumer problem using mutex.

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

#define BUFFER_SIZE 5

// Shared Data
int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;
int count = 0; // We need an explicit counter since we don't have semaphores!

// Synchronization Primitives
pthread_mutex_t mutex;
pthread_cond_t cond_producer; // Condition to wait on if buffer is FULL
pthread_cond_t cond_consumer; // Condition to wait on if buffer is EMPTY

void* producer(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 5; i++) {
        int item = rand() % 100; // Generate a random item

        // 1. Lock the buffer
        pthread_mutex_lock(&mutex);

        // 2. Wait if the buffer is full
        // We use a 'while' loop to prevent accidental wake-ups (Spurious Wakeups)
        while (count == BUFFER_SIZE) {
            printf("Producer %d is waiting (Buffer Full)...\n", id);
            pthread_cond_wait(&cond_producer, &mutex); 
            // This safely puts the thread to sleep AND unlocks the mutex temporarily
        }

        // --- CRITICAL SECTION ---
        buffer[in] = item;
        printf("Producer %d produced item: %d at index %d\n", id, item, in);
        in = (in + 1) % BUFFER_SIZE;
        count++; // Manually track how many items are in the buffer

        // 3. Wake up any sleeping consumers now that there is an item
        pthread_cond_signal(&cond_consumer);
        
        // 4. Unlock the buffer
        pthread_mutex_unlock(&mutex);

        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 5; i++) {
        
        // 1. Lock the buffer
        pthread_mutex_lock(&mutex);

        // 2. Wait if the buffer is empty
        while (count == 0) {
            printf("Consumer %d is waiting (Buffer Empty)...\n", id);
            pthread_cond_wait(&cond_consumer, &mutex);
        }

        // --- CRITICAL SECTION ---
        int item = buffer[out];
        printf("Consumer %d consumed item: %d from index %d\n", id, item, out);
        out = (out + 1) % BUFFER_SIZE;
        count--; // Manually track that an item was removed

        // 3. Wake up any sleeping producers now that there is free space
        pthread_cond_signal(&cond_producer);
        
        // 4. Unlock the buffer
        pthread_mutex_unlock(&mutex);

        sleep(2);
    }
    return NULL;
}

int main() {
    pthread_t prod[2], cons[2];
    int id[2] = {1, 2};

    // Initialize Mutex and Condition Variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond_producer, NULL);
    pthread_cond_init(&cond_consumer, NULL);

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

    // Clean up system resources
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond_producer);
    pthread_cond_destroy(&cond_consumer);

    printf("Simulation Complete!\n");
    return 0;
}