/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    READER-WRITER PROBLEM USING SEMAPHORES
 *    Protects reader counter and critical section database updates.
 * ==============================================================================
 */

// 21. Write a program to solve reader-writer problem using semaphore.

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t wrt;    // Protects the shared data (locks out writers)
sem_t mutex;  // Protects the read_count variable (acts as a binary lock)

int read_count = 0;
int shared_data = 0; // The actual data being read/written

void* reader(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 2; i++) { // Loop to simulate continuous reading
        
        // --- ENTRY SECTION ---
        sem_wait(&mutex);
        read_count++;
        if (read_count == 1) {
            // First reader locks the 'wrt' semaphore.
            // Writers are now blocked.
            sem_wait(&wrt); 
        }
        sem_post(&mutex);


        // --- CRITICAL SECTION (READING) ---
        // Multiple readers can be here at the exact same time!
        printf("Reader %d sees data = %d\n", id, shared_data);
        sleep(1); // Simulate time taken to read


        // --- EXIT SECTION ---
        sem_wait(&mutex);
        read_count--;
        if (read_count == 0) {
            // Very last reader unlocks the 'wrt' semaphore.
            // Writers can now enter.
            sem_post(&wrt); 
        }
        sem_post(&mutex);
        
        sleep(1); // Give others a chance to run
    }
    return NULL;
}

void* writer(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 2; i++) { // Loop to simulate continuous writing
        
        // Wait until NO readers and NO writers are inside
        sem_wait(&wrt);
        
        // --- CRITICAL SECTION (WRITING) ---
        shared_data++;
        printf("Writer %d updated data to = %d\n", id, shared_data);
        sleep(1); // Simulate time taken to write
        
        // Unlock for the next reader or writer
        sem_post(&wrt);
        
        sleep(2); // Writers sleep longer to let readers read
    }
    return NULL;
}

int main() {
    // Creating 3 readers and 2 writers for the simulation
    pthread_t r[3], w[2]; 
    int id[3] = {1, 2, 3}; 

    // Initialize both semaphores to 1 (Unlocked)
    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);

    // Spawn the threads
    for (int i = 0; i < 3; i++) pthread_create(&r[i], NULL, reader, &id[i]);
    for (int i = 0; i < 2; i++) pthread_create(&w[i], NULL, writer, &id[i]);

    // Wait for all threads to finish executing
    for (int i = 0; i < 3; i++) pthread_join(r[i], NULL);
    for (int i = 0; i < 2; i++) pthread_join(w[i], NULL);

    // Clean up system resources
    sem_destroy(&mutex);
    sem_destroy(&wrt);

    return 0;
}