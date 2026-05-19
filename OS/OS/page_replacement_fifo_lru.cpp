/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    PAGE REPLACEMENT: FIFO vs. LRU
 *    Evicts physical memory blocks based on arrival queue or least recent usage.
 * ==============================================================================
 */

// 47. Write a program to implement following page replacement algorithms : FIFO, LRU

#include <iostream>
using namespace std;

void get_input(int pages[], int &n, int &f) {
    cout << "\nEnter number of frames: ";
    cin >> f;
    cout << "Enter number of pages: ";
    cin >> n;
    cout << "Enter the reference string (space separated): ";
    for (int i = 0; i < n; i++) {
        cin >> pages[i];
    }
}

void display_frames(int frames[], int f) {
    for (int i = 0; i < f; i++) {
        if (frames[i] != -1) {
            cout << frames[i] << " ";
        } else {
            cout << "- ";
        }
    }
}

void calculateFIFO() {
    int pages[1000], frames[100], n, f;
    get_input(pages, n, f);

    for (int i = 0; i < f; i++) {
        frames[i] = -1;
    }

    int faults = 0, pointer = 0;

    cout << "\nPage\tFrames\t\tFault/Hit\n";
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        cout << pages[i] << "\t";
        if (found == 0) {
            frames[pointer] = pages[i];
            pointer = (pointer + 1) % f;
            faults++;
            display_frames(frames, f);
            cout << "\t\tFault\n";
        } else {
            display_frames(frames, f);
            cout << "\t\tHit\n";
        }
    }
    cout << "\nTotal Page Faults (FIFO): " << faults << "\n";
}

void calculateLRU() {
    int pages[1000], frames[100], n, f;
    get_input(pages, n, f);

    for (int i = 0; i < f; i++) {
        frames[i] = -1;
    }

    int faults = 0;

    cout << "\nPage\tFrames\t\tFault/Hit\n";
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        cout << pages[i] << "\t";
        if (found == 0) {
            int empty_idx = -1;
            for (int j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    empty_idx = j;
                    break;
                }
            }

            if (empty_idx != -1) {
                frames[empty_idx] = pages[i];
            } else {
                int lru_idx = -1;
                int farthest = i;
                for (int j = 0; j < f; j++) {
                    int k;
                    for (k = i - 1; k >= 0; k--) {
                        if (frames[j] == pages[k]) {
                            break;
                        }
                    }
                    if (k < farthest) {
                        farthest = k;
                        lru_idx = j;
                    }
                }
                frames[lru_idx] = pages[i];
            }
            faults++;
            display_frames(frames, f);
            cout << "\t\tFault\n";
        } else {
            display_frames(frames, f);
            cout << "\t\tHit\n";
        }
    }
    cout << "\nTotal Page Faults (LRU): " << faults << "\n";
}

int main() {
    int choice;
    do {
        cout << "\nPage Replacement Algorithms\n";
        cout << "1) FIFO\n2) LRU\n3) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                calculateFIFO();
                break;
            case 2:
                calculateLRU();
                break;
            case 3:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 3);
    
    return 0;
}