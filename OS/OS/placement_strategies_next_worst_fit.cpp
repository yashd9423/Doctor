/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    MEMORY PLACEMENT: Next Fit vs. Worst Fit
 *    Contrasts rolling pointer placement (Next Fit) with largest partition wastage (Worst Fit).
 * ==============================================================================
 */

// 50. Write a program to implement following placement strategies : Next fit, Worst fit

#include <iostream>
using namespace std;

void copyArray(int src[], int dest[], int size){
    for(int i=0;i<size;i++){
        dest[i] = src[i];
    }
}

void printAllocation(int processSize[], int allocation[], int n){
    cout << "\nProcess No.\tProcess Size\tBlock No.\n";
    for(int i=0;i<n;i++){
        cout << " " << i+1 << "\t\t" << processSize[i] << "\t\t";
        if(allocation[i]!=-1){
            cout << allocation[i]+1 << "\n";
        }
        else{
            cout << "Not Allocated\n";
        }
    }
}

void nextFit(int blockSize[], int m, int processSize[], int n){
    int allocation[100];
    for(int i=0;i<n;i++){
        allocation[i] = -1;
    }
    
    int j = 0; // Pointer to keep track of the last allocated block
    
    for(int i=0;i<n;i++){
        int count = 0;
        // Search a maximum of 'm' blocks starting from the last allocated block 'j'
        while(count < m){
            if(blockSize[j] >= processSize[i]){
                allocation[i] = j;
                blockSize[j] -= processSize[i];
                break; // Leave 'j' exactly where it is for the next process to start from
            }
            j = (j + 1) % m; // Wrap around to the beginning if we hit the end
            count++;
        }
    }
    printAllocation(processSize, allocation, n);
}

void worstFit(int blockSize[], int m, int processSize[], int n){
    int allocation[100];
    for(int i=0;i<n;i++){
        allocation[i] = -1;
    }
    
    for(int i=0;i<n;i++){
        int worstIdx = -1;
        for(int j=0;j<m;j++){
            if(blockSize[j] >= processSize[i]){
                // Find the block that leaves the MAXIMUM leftover space
                if(worstIdx == -1 || blockSize[j] > blockSize[worstIdx]){
                    worstIdx = j;
                }
            }
        }
        if(worstIdx != -1){
            allocation[i] = worstIdx;
            blockSize[worstIdx] -= processSize[i];
        }
    }
    printAllocation(processSize, allocation, n);
}

int main(){
    int m,n;
    int originalBlockSize[100], originalProcessSize[100];
    int currentBlockSize[100];
    
    cout << "\nMemory Placement Strategies Simulator\n";
    cout << "Enter number of memory blocks: ";
    cin >> m;
    
    cout << "Enter size of each block:\n";
    for(int i=0;i<m;i++){
        cout << "Block " << i+1 << ": ";
        cin >> originalBlockSize[i];
    }
    
    cout << "Enter number of processes: ";
    cin >> n;
    
    cout << "Enter size of each process:\n";
    for(int i=0;i<n;i++){
        cout << "Process " << i+1 << ": ";
        cin >> originalProcessSize[i];
    }

    int choice;
    do{
        cout << "\nPlacement Strategies Menu\n";
        cout << "1) Next Fit\n2) Worst Fit\n3) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // Reset the block sizes for every run so algorithms are tested on identical starting memory
        copyArray(originalBlockSize, currentBlockSize, m);

        switch(choice){
            case 1:
                cout << "\n--- Next Fit Allocation ---";
                nextFit(currentBlockSize, m, originalProcessSize, n);
                break;
            case 2:
                cout << "\n--- Worst Fit Allocation ---";
                worstFit(currentBlockSize, m, originalProcessSize, n);
                break;
            case 3:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while(choice!=3);
    
    return 0;
}