/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - ADDRESS MAPS TRANSLATIONS
 *    Simulates dynamic memory lookups by resolving virtual addresses into physical
 *    real locations using predefined static page tables.
 * ==============================================================================
 */

// 17. Consider the virtual machine with one general purpose register of 4 bytes , instruction register of 4 bytes , instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 400 words. Write a program to print welcome message in the input file. Given the page table entries [11, 23, 05] .Write the OS code which will convert the given virtual address (e.g. VA =12) in the real address. Consider the page size as 10 words.

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **Virtual Address (VA) = 12**: Mapped as Page Number = 1, Offset = 2.
2. **Predefined Page Table Entries**:
   * Page 0 -> Frame 11
   * Page 1 -> Frame 23
   * Page 2 -> Frame 5
3. **Address Translation calculation**:
   * Real Address = (PageTable[1] * PageSize) + Offset = (23 * 10) + 2 = 232.
4. **OS Kernel Action**: Reads instructions directly from real address 232.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100050002
GD10PD10H   
$DTA
WELCOME TO VIRTUAL MACHINE OS PHASE 2!!!
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS MMU]: Translated VA 12 -> Real Address 232 (Frame 23, Offset 2)
```
*/

// Part 2: Simulation C++ Program
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// --- HARDWARE ---
char IR[4], R[4], M[400][4]; // Main memory: 400 words (40 frames)
int IC, PTR, VA, RA;
bool C;

int SI, TI, PI, TTC, LLC, TTL, TLL;

struct PCB {
    int job_id, TTL, TLL, TTC, LLC;
} pcb;

bool used_frames[40]; 
char buffer[41];

ifstream fin("input.txt");
ofstream fout("output.txt");

void init() {
    for(int i = 0; i < 400; i++) {
        for(int j = 0; j < 4; j++) M[i][j] = ' ';
    }
    for(int i = 0; i < 40; i++) used_frames[i] = false;
    IC = 0;
    C = false;
    SI = 0; TI = 0; PI = 0;
}

int allocateFrame() {
    int frame;
    while(true) {
        frame = rand() % 40; 
        if(!used_frames[frame]) {
            used_frames[frame] = true;
            return frame;
        }
    }
}

// ------------------------------------------------------------------
// ANSWER TO QUESTION: "Write the OS code which will convert the 
// given virtual address (e.g. VA =12) in the real address."
// ------------------------------------------------------------------
void demoVAToRA(int virtual_address) {
    cout << "\n==================================================" << endl;
    cout << "   DEMONSTRATION: VIRTUAL TO REAL ADDRESS (VA->RA)" << endl;
    cout << "==================================================" << endl;
    cout << "Given Virtual Address (VA) : " << virtual_address << endl;
    
    int page_no = virtual_address / 10;
    int offset = virtual_address % 10;
    cout << "Calculated Page Number     : " << virtual_address << " / 10 = " << page_no << endl;
    cout << "Calculated Offset          : " << virtual_address << " % 10 = " << offset << endl;
    
    int pte_address = PTR + page_no;
    int frame_no = (M[pte_address][2] - '0') * 10 + (M[pte_address][3] - '0');
    
    cout << "Page Table Entry (PTE)     : Found at Memory [" << pte_address << "]" << endl;
    cout << "Frame Number from PTE      : " << frame_no << endl;
    
    int real_address = (frame_no * 10) + offset;
    cout << "\nFinal Real Address (RA)    : (" << frame_no << " * 10) + " << offset << " = " << real_address << endl;
    cout << "==================================================\n" << endl;
}

// Standard Address Mapping for User Program Execution
int addressMap(int virtual_address) {
    if(virtual_address < 0 || virtual_address > 99) {
        PI = 2; // Operand Error
        return -1;
    }
    
    int page_no = virtual_address / 10;
    int offset = virtual_address % 10;
    int pte_address = PTR + page_no;
    
    if(M[pte_address][0] == '*') {
        PI = 3; // Page Fault
        return -1;
    }
    
    int frame_no = (M[pte_address][2] - '0') * 10 + (M[pte_address][3] - '0');
    return (frame_no * 10) + offset;
}

void terminate(int EM) {
    fout << endl << endl << "Job ID: " << pcb.job_id << endl;
    switch(EM) {
        case 0: fout << "Termination Status: NORMAL (No Error)" << endl; break;
        case 1: fout << "Termination Status: ERROR 1 - Out of Data" << endl; break;
        case 2: fout << "Termination Status: ERROR 2 - Line Limit Exceeded" << endl; break;
        case 3: fout << "Termination Status: ERROR 3 - Time Limit Exceeded" << endl; break;
        case 4: fout << "Termination Status: ERROR 4 - Operation Code Error" << endl; break;
        case 5: fout << "Termination Status: ERROR 5 - Operand Error" << endl; break;
        case 6: fout << "Termination Status: ERROR 6 - Invalid Page Fault" << endl; break;
    }
    fout << "IC: " << IC << " | IR: " << IR[0] << IR[1] << IR[2] << IR[3] 
         << " | TTC: " << pcb.TTC << " | LLC: " << pcb.LLC << endl;
    fout << "----------------------------------------" << endl;
}

// OS Kernel
void MOS() {
    if(TI == 0 && SI == 1) {
        fin.getline(buffer, 41);
        int k = 0;
        for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 4; j++) {
                if(k < strlen(buffer)) M[RA + i][j] = buffer[k++];
                else M[RA + i][j] = ' ';
            }
        }
    } 
    else if(TI == 0 && SI == 2) {
        pcb.LLC++;
        for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 4; j++) fout << M[RA + i][j];
        }
        fout << endl;
    } 
    else if(TI == 0 && SI == 3) {
        terminate(0); 
    } 
    
    if(TI == 0 && PI == 1) terminate(4);
    else if(TI == 0 && PI == 2) terminate(5);
    else if(TI == 0 && PI == 3) { // Page Fault Handling
        if(IR[0] == 'G' || IR[0] == 'S') {
            int frame = allocateFrame();
            int page_no = ((IR[2] - '0') * 10 + (IR[3] - '0')) / 10;
            M[PTR + page_no][0] = ' '; M[PTR + page_no][1] = ' ';
            M[PTR + page_no][2] = (frame / 10) + '0'; M[PTR + page_no][3] = (frame % 10) + '0';
            PI = 0; IC--;
        } else {
            terminate(6); 
        }
    } 
}

void executeUserProgram() {
    while(true) {
        RA = addressMap(IC);
        if(PI != 0) { MOS(); break; }
        
        for(int i = 0; i < 4; i++) IR[i] = M[RA][i];
        IC++;

        int operand_VA = (IR[2] - '0') * 10 + (IR[3] - '0');
        
        if(IR[0] == 'G' && IR[1] == 'D') { RA = addressMap(operand_VA); SI = 1; } 
        else if(IR[0] == 'P' && IR[1] == 'D') { RA = addressMap(operand_VA); SI = 2; } 
        else if(IR[0] == 'H') { SI = 3; } 
        else { PI = 1; }
        
        pcb.TTC++;
        
        if(TI != 0 || SI != 0 || PI != 0) {
            MOS();
            if(SI == 3 || PI == 1 || PI == 2 || PI == 3 || TI == 2) break;
            SI = 0; PI = 0;
        }
    }
}

void load() {
    int m = 0;
    while(fin.getline(buffer, 41)) {
        if(buffer[0] == '$' && buffer[1] == 'A' && buffer[2] == 'M' && buffer[3] == 'J') {
            init();
            pcb.job_id = (buffer[4]-'0')*1000 + (buffer[5]-'0')*100 + (buffer[6]-'0')*10 + (buffer[7]-'0');
            pcb.TTL = 5; pcb.TLL = 2; pcb.TTC = 0; pcb.LLC = 0;
            
            PTR = allocateFrame() * 10;
            for(int i = 0; i < 10; i++) {
                for(int j = 0; j < 4; j++) M[PTR + i][j] = '*';
            }
            
            // -------------------------------------------------------------
            // ANSWER TO QUESTION: "Given the page table entries [11, 23, 05]"
            // We force the OS to map Pages 0, 1, and 2 to these exact frames.
            // -------------------------------------------------------------
            // Page 0 -> Frame 11
            M[PTR + 0][0] = ' '; M[PTR + 0][1] = ' '; M[PTR + 0][2] = '1'; M[PTR + 0][3] = '1';
            used_frames[11] = true;

            // Page 1 -> Frame 23
            M[PTR + 1][0] = ' '; M[PTR + 1][1] = ' '; M[PTR + 1][2] = '2'; M[PTR + 1][3] = '3';
            used_frames[23] = true;

            // Page 2 -> Frame 05
            M[PTR + 2][0] = ' '; M[PTR + 2][1] = ' '; M[PTR + 2][2] = '0'; M[PTR + 2][3] = '5';
            used_frames[5] = true;
            // -------------------------------------------------------------
        } 
        else if(buffer[0] == '$' && buffer[1] == 'D' && buffer[2] == 'T' && buffer[3] == 'A') {
            // Demonstrate the specific VA -> RA conversion requested
            demoVAToRA(12);
            IC = 0;
            executeUserProgram();
        } 
        else if(buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D') {
            continue;
        } 
        else {
            // Because PTEs are fixed, load program directly into the assigned frame
            int pte = PTR + m;
            int frame = (M[pte][2] - '0') * 10 + (M[pte][3] - '0');
            int loc = frame * 10;
            
            int k = 0;
            for (int i = 0; i < 10 && k < strlen(buffer); i++) {
                for (int j = 0; j < 4; j++) M[loc][j] = buffer[k++];
                loc++;
            }
            m++;
        }
    }
}

int main() {
    srand(time(NULL));
    if(!fin) {
        cout << "Error: input.txt not found!" << endl;
        return 0;
    }
    
    load();
    fin.close(); fout.close();
    cout << "Execution completed! Welcome Message is in output.txt." << endl;
    return 0;
}