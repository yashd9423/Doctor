/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    MEMORY PLACEMENT: First Fit vs. Best Fit
 *    Maps processes to block slots using linear searches or smallest wastage fits.
 * ==============================================================================
 */

// 49. Write a program to implement following placement strategies : First fit, Best fit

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

void firstFit(int blockSize[], int m, int processSize[], int n){
    int allocation[100];
    for(int i=0;i<n;i++){
        allocation[i] = -1;
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(blockSize[j]>=processSize[i]){
                allocation[i] = j;
                blockSize[j] -= processSize[i];
                break;
            }
        }
    }
    printAllocation(processSize, allocation, n);
}

void bestFit(int blockSize[], int m, int processSize[], int n){
    int allocation[100];
    for(int i=0;i<n;i++){
        allocation[i] = -1;
    }
    for(int i=0;i<n;i++){
        int bestIdx = -1;
        for(int j=0;j<m;j++){
            if(blockSize[j]>=processSize[i]){
                if(bestIdx==-1 || blockSize[j]<blockSize[bestIdx]){
                    bestIdx = j;
                }
            }
        }
        if(bestIdx!=-1){
            allocation[i] = bestIdx;
            blockSize[bestIdx] -= processSize[i];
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
        cout << "1) First Fit\n2) Best Fit\n3) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        // Reset the block sizes for every run so algorithms are tested on identical starting memory
        copyArray(originalBlockSize, currentBlockSize, m);

        switch(choice){
            case 1:
                cout << "\n--- First Fit Allocation ---";
                firstFit(currentBlockSize, m, originalProcessSize, n);
                break;
            case 2:
                cout << "\n--- Best Fit Allocation ---";
                bestFit(currentBlockSize, m, originalProcessSize, n);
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