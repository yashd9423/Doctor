/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    READER-WRITER MUTUAL EXCLUSION
 *    Implements read-preferred concurrency where multiple readers can access data
 *    simultaneously, but writers get exclusive access.
 * ==============================================================================
 */

// 6. Write a program to solve reader-writer problem using mutex.

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// Mutex locks
pthread_mutex_t wrt;    // Protects the shared data (locks out writers)
pthread_mutex_t mutex;  // Protects the read_count variable

// Shared resources
int read_count = 0;
int shared_data = 0;    // The actual data being read/written

void* reader(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 2; i++) { // Loop to simulate continuous reading
        
        // --- ENTRY SECTION ---
        pthread_mutex_lock(&mutex);
        read_count++;
        if (read_count == 1) {
            // The first reader locks the 'wrt' mutex.
            // This prevents any writers from entering while readers are inside.
            pthread_mutex_lock(&wrt); 
        }
        pthread_mutex_unlock(&mutex);


        // --- CRITICAL SECTION (READING) ---
        // Multiple readers can be here at the exact same time!
        printf("Reader %d sees data = %d\n", id, shared_data);
        sleep(1); // Simulate time taken to read


        // --- EXIT SECTION ---
        pthread_mutex_lock(&mutex);
        read_count--;
        if (read_count == 0) {
            // The very last reader unlocks the 'wrt' mutex.
            // This finally allows a waiting writer to take their turn.
            pthread_mutex_unlock(&wrt); 
        }
        pthread_mutex_unlock(&mutex);
        
        sleep(1); // Give others a chance to run
    }
    return NULL;
}

void* writer(void* arg) {
    int id = *((int*)arg);

    for (int i = 0; i < 2; i++) { // Loop to simulate continuous writing
        
        // Wait until NO readers and NO writers are inside
        pthread_mutex_lock(&wrt);
        
        // --- CRITICAL SECTION (WRITING) ---
        shared_data++;
        printf("Writer %d updated data to = %d\n", id, shared_data);
        sleep(1); // Simulate time taken to write
        
        // Unlock for the next reader or writer
        pthread_mutex_unlock(&wrt);
        
        sleep(2); // Writers sleep longer to let readers read
    }
    return NULL;
}

int main() {
    // We will create 3 readers and 2 writers for this simulation
    pthread_t r[3], w[2]; 
    int id[3] = {1, 2, 3}; 

    // Initialize the mutexes (NULL means default attributes)
    pthread_mutex_init(&mutex, NULL);
    pthread_mutex_init(&wrt, NULL);

    // Spawn the threads
    for (int i = 0; i < 3; i++) pthread_create(&r[i], NULL, reader, &id[i]);
    for (int i = 0; i < 2; i++) pthread_create(&w[i], NULL, writer, &id[i]);

    // Wait for all threads to finish executing
    for (int i = 0; i < 3; i++) pthread_join(r[i], NULL);
    for (int i = 0; i < 2; i++) pthread_join(w[i], NULL);

    // Clean up system resources
    pthread_mutex_destroy(&mutex);
    pthread_mutex_destroy(&wrt);

    return 0;
}