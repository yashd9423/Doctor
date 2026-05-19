/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    ADDRESS TRANSLATION USING PAGING
 *    Translates virtual logic addresses using standard Page Table maps.
 * ==============================================================================
 */

// 52. Write a program to implement address translation using paging.

#include <iostream>
using namespace std;

void calculatePaging(){
    int page_table[100], num_pages, page_size, logical_addr;

    cout << "\nEnter Page Size: ";
    cin >> page_size;

    cout << "Enter number of pages: ";
    cin >> num_pages;

    // Build the Page Table
    cout << "Enter the frame number for each page (-1 if not in memory):\n";
    for(int i = 0; i < num_pages; i++){
        cout << "Page " << i << ": ";
        cin >> page_table[i];
    }

    cout << "\nEnter Logical Address to convert: ";
    cin >> logical_addr;

    // Core Paging Logic
    int page_num = logical_addr / page_size;
    int offset = logical_addr % page_size;

    cout << "\n--- Paging Translation --- \n";
    cout << "Logical Address: " << logical_addr << "\n";
    cout << "Calculated Page Number: " << logical_addr << " / " << page_size << " = " << page_num << "\n";
    cout << "Calculated Offset: " << logical_addr << " % " << page_size << " = " << offset << "\n";

    // Error Checking and Translation
    if(page_num >= num_pages || page_num < 0){
        cout << "Error: Page number out of bounds.\n";
    }
    else if(page_table[page_num] == -1){
        cout << "Error: Page Fault. Page is not in physical memory.\n";
    }
    else{
        int frame_num = page_table[page_num];
        int physical_addr = (frame_num * page_size) + offset;
        
        cout << "Mapped Frame Number: " << frame_num << "\n";
        cout << "Final Physical Address: (" << frame_num << " * " << page_size << ") + " << offset << " = " << physical_addr << "\n";
    }
}

int main(){
    int choice;
    do{
        cout << "\nPaging Address Translation Simulator\n";
        cout << "1) Perform Paging Translation\n2) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice){
            case 1:
                calculatePaging();
                break;
            case 2:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while(choice != 2);
    
    return 0;
}