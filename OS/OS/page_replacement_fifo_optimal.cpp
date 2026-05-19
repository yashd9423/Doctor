/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    PAGE REPLACEMENT: FIFO vs. OPTIMAL
 *    Compares linear arrival queue eviction (FIFO) with future-aware lookahead (Optimal).
 * ==============================================================================
 */

// 48. Write a program to implement following page replacement algorithms : FIFO, Optimal

#include <iostream>
using namespace std;

void get_input(int pages[], int &n, int &f){
    cout << "\nEnter number of frames: ";
    cin >> f;
    cout << "Enter number of pages: ";
    cin >> n;
    cout << "Enter the reference string (space separated): ";
    for(int i=0;i<n;i++){
        cin >> pages[i];
    }
}

void display_frames(int frames[], int f){
    for(int i=0;i<f;i++){
        if(frames[i]!=-1){
            cout << frames[i] << " ";
        }
        else{
            cout << "- ";
        }
    }
}

void calculateFIFO(){
    int pages[1000], frames[100], n,f;
    get_input(pages,n,f);

    for(int i=0;i<f;i++){
        frames[i] = -1;
    }

    int faults=0, pointer=0;

    cout << "\nPage\tFrames\t\tFault/Hit\n";
    for(int i=0;i<n;i++){
        int found=0;
        for(int j=0;j<f;j++){
            if(frames[j]==pages[i]){
                found = 1;
                break;
            }
        }

        cout << pages[i] << "\t";
        if(found==0){
            frames[pointer] = pages[i];
            pointer = (pointer+1)%f;
            faults++;
            display_frames(frames, f);
            cout << "\t\tFault\n";
        }
        else{
            display_frames(frames, f);
            cout << "\t\tHit\n";
        }
    }
    cout << "\nTotal Page Faults (FIFO): " << faults << "\n";
}

void calculateOptimal(){
    int pages[1000], frames[100], n,f;
    get_input(pages,n,f);

    for(int i=0;i<f;i++){
        frames[i] = -1;
    }
    int faults=0;

    cout << "\nPage\tFrames\t\tFault/Hit\n";
    for(int i=0;i<n;i++){
        int found=0;
        for(int j=0;j<f;j++){
            if(frames[j]==pages[i]){
                found = 1;
                break;
            }
        }

        cout << pages[i] << "\t";
        if(found==0){
            int empty_idx = -1;
            for(int j=0;j<f;j++){
                if(frames[j]==-1){
                    empty_idx = j;
                    break;
                }
            }

            if(empty_idx!=-1){
                frames[empty_idx] = pages[i];
            }
            else{
                int opt_idx = -1;
                int farthest = i;
                for(int j=0;j<f;j++){
                    int k;
                    // Look ahead into the FUTURE reference string
                    for(k=i+1;k<n;k++){
                        if(frames[j]==pages[k]){
                            break;
                        }
                    }
                    // If a page is NEVER used again, replace it immediately
                    if(k==n){
                        opt_idx = j;
                        break;
                    }
                    // Otherwise, find the one used furthest in the future
                    if(k>farthest){
                        farthest = k;
                        opt_idx = j;
                    }
                }
                frames[opt_idx] = pages[i];
            }
            faults++;
            display_frames(frames, f);
            cout << "\t\tFault\n";
        }
        else{
            display_frames(frames, f);
            cout << "\t\tHit\n";
        }
    }
    cout << "\nTotal Page Faults (Optimal): " << faults << "\n";
}

int main(){
    int choice;
    do{
        cout << "\nPage Replacement Algorithms\n";
        cout << "1) FIFO\n2) Optimal\n3) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice){
            case 1:
                calculateFIFO();
                break;
            case 2:
                calculateOptimal();
                break;
            case 3:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while(choice!=3);
    
    return 0;
}