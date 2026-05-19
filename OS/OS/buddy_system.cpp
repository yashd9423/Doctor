/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    BUDDY SYSTEM ALLOCATION
 *    Allocates memory partitions recursively in powers of 2. Merges buddies back
 *    together on release to prevent external fragmentation.
 * ==============================================================================
 */

// 51. Write a program to implement buddy system.

#include <iostream>
using namespace std;

struct Block{
    int id, start_addr, size, is_free;
};

int nextPowerOf2(int n){
    int p=1;
    while(p<n){
        p *= 2;
    }
    return p;
}

void initializeMemory(Block mem[], int &num_blocks, int &total_mem){
    cout << "\nEnter total memory size: ";
    cin >> total_mem;
    
    total_mem = nextPowerOf2(total_mem);
    
    mem[0].id = -1;
    mem[0].start_addr = 0;
    mem[0].size = total_mem;
    mem[0].is_free = 1;
    num_blocks = 1;
    
    cout << "Memory initialized to power of 2: " << total_mem << "\n";
}

void allocateMemory(Block mem[], int &num_blocks){
    int pid, req_size;
    cout << "\nEnter Process ID: ";
    cin >> pid;
    cout << "Enter memory requested: ";
    cin >> req_size;

    int target_size = nextPowerOf2(req_size);
    int best_idx = -1;

    for(int i=0;i<num_blocks;i++){
        if(mem[i].is_free==1 && mem[i].size>=target_size){
            if(best_idx==-1 || mem[i].size<mem[best_idx].size){
                best_idx = i;
            }
        }
    }

    if(best_idx==-1){
        cout << "Allocation Failed: Not enough memory for Process " << pid << "\n";
        return;
    }

    while(mem[best_idx].size>target_size){
        for(int i=num_blocks;i>best_idx;i--){
            mem[i] = mem[i-1];
        }
        
        mem[best_idx].size /= 2;
        
        mem[best_idx+1].size = mem[best_idx].size;
        mem[best_idx+1].start_addr = mem[best_idx].start_addr + mem[best_idx].size;
        mem[best_idx+1].is_free = 1;
        mem[best_idx+1].id = -1;
        
        num_blocks++;
    }

    mem[best_idx].is_free = 0;
    mem[best_idx].id = pid;
    cout << "Process " << pid << " allocated " << target_size << " units at Address " << mem[best_idx].start_addr << "\n";
}

void deallocateMemory(Block mem[], int &num_blocks){
    int pid;
    cout << "\nEnter Process ID to deallocate: ";
    cin >> pid;

    int found=0;
    for(int i=0;i<num_blocks;i++){
        if(mem[i].id==pid){
            mem[i].is_free = 1;
            mem[i].id = -1;
            cout << "Process " << pid << " memory freed at Address " << mem[i].start_addr << "\n";
            found = 1;
        }
    }

    if(found==0){
        cout << "Process " << pid << " not found!\n";
        return;
    }

    int merged=1;
    while(merged==1){
        merged = 0;
        for(int i=0;i<num_blocks-1;i++){
            if(mem[i].is_free == 1 && mem[i+1].is_free == 1 && mem[i].size == mem[i+1].size){
                if(mem[i].start_addr % (mem[i].size*2) == 0){
                    mem[i].size *= 2;
                    
                    for(int j=i+1;j<num_blocks-1;j++){
                        mem[j] = mem[j+1];
                    }
                    num_blocks--;
                    merged = 1;
                    break;
                }
            }
        }
    }
}

void displayMemory(Block mem[], int num_blocks){
    cout << "\nStart Address\tSize\tStatus\t\tProcess ID\n";
    for(int i=0;i<num_blocks;i++){
        cout << mem[i].start_addr << "\t\t" << mem[i].size << "\t";
        if(mem[i].is_free == 1){
            cout << "Free\t\t-\n";
        }
        else{
            cout << "Allocated\t" << mem[i].id << "\n";
        }
    }
}

int main(){
    int choice;
    Block mem[1000];
    int num_blocks=0;
    int total_mem=0;

    do{
        cout << "\nBuddy System Allocator\n";
        cout << "1) Initialize Memory\n2) Allocate Memory\n3) Deallocate Memory\n4) Display Memory\n5) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice){
            case 1:
                initializeMemory(mem, num_blocks, total_mem);
                break;
            case 2:
                if(num_blocks==0){
                    cout << "Initialize memory first.\n";
                }
                else{
                    allocateMemory(mem, num_blocks);
                }
                break;
            case 3:
                if(num_blocks==0){
                    cout << "Initialize memory first.\n";
                }
                else{
                    deallocateMemory(mem, num_blocks);
                }
                break;
            case 4:
                if(num_blocks==0){
                    cout << "Initialize memory first.\n";
                }
                else{
                    displayMemory(mem, num_blocks);
                }
                break;
            case 5:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while(choice!=5);
    return 0;
}