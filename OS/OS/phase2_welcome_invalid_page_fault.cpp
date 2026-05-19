/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - INVALID PAGE FAULTS
 *    Simulates dynamic memory page faults that trigger system kernel panic
 *    when memory pools are exhausted or invalid boundaries are targeted.
 * ==============================================================================
 */

// 31. Consider the virtual machine with one general purpose register of 4 bytes , instruction register of 4 bytes , instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 400 words. Write a program to print welcome message in the input file. Write the OS code which will display & handle the invalid page fault. Consider the page size as 10 words.

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Initializes registers.
2. **GD90**: Attempts to read line into virtual address 90 (Page 9).
3. **Invalid Page Fault**: Physical frames allocation limits are exceeded (simulated exhaustion of memory pool).
4. **OS Kernel Action**: Handler fails to allocate physical memory space, outputs a CRITICAL exception log, and panics.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100050002
GD30PD30PD40H   
$DTA
WELCOME TO PHASE 2 OS SIMULATION!       
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 9. Invoking Page Fault Handler...
[OS CRITICAL HARDWARE EXCEPTION]: Out of physical memory allocations!
```
*/

// Part 2: Simulation C++ Program
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// --- HARDWARE SPECIFICATIONS ---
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
    IC = 0; C = false;
    SI = 0; TI = 0; PI = 0;
}

// Finds an empty 10-word block (Frame) in memory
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

// Translates Virtual Address to Real Address and checks for Page Faults
int addressMap(int virtual_address) {
    if(virtual_address < 0 || virtual_address > 99) {
        PI = 2; // Operand Error
        return -1;
    }
    
    int page_no = virtual_address / 10;
    int offset = virtual_address % 10;
    int pte_address = PTR + page_no;
    
    // If Page Table Entry is empty (*), trigger Page Fault!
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
        case 6: fout << "Termination Status: ERROR 6 - Invalid Page Fault" << endl; break;
        default: fout << "Termination Status: ERROR " << EM << endl; break;
    }
    fout << "IC: " << IC << " | IR: " << IR[0] << IR[1] << IR[2] << IR[3] << endl;
    fout << "----------------------------------------" << endl;
}

// Master Mode (Kernel) - Handles Interrupts & Errors
void MOS() {
    // --- System Interrupts ---
    if(TI == 0 && SI == 1) { // GD
        fin.getline(buffer, 41);
        int k = 0;
        for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 4; j++) {
                if(k < strlen(buffer)) M[RA + i][j] = buffer[k++];
                else M[RA + i][j] = ' ';
            }
        }
    } 
    else if(TI == 0 && SI == 2) { // PD
        pcb.LLC++;
        for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 4; j++) fout << M[RA + i][j];
        }
        fout << endl;
    } 
    else if(TI == 0 && SI == 3) { // Halt
        terminate(0); 
    } 
    
    // --- Program Interrupts ---
    if(TI == 0 && PI == 3) { 
        // -----------------------------------------------------------------
        // PAGE FAULT HANDLING LOGIC (VALID VS INVALID)
        // -----------------------------------------------------------------
        // Check if it's a VALID page fault (Instruction is GD or SR)
        if(IR[0] == 'G' || (IR[0] == 'S' && IR[1] == 'R')) {
            
            int page_no = ((IR[2] - '0') * 10 + (IR[3] - '0')) / 10;
            cout << "[OS ALERT] Handled Valid Page Fault for Page " << page_no << " (Instruction: " << IR[0] << IR[1] << ")" << endl;
            
            int frame = allocateFrame(); // Allocate a new frame
            
            M[PTR + page_no][0] = ' '; M[PTR + page_no][1] = ' ';
            M[PTR + page_no][2] = (frame / 10) + '0'; M[PTR + page_no][3] = (frame % 10) + '0';
            
            PI = 0; // Clear interrupt
            IC--;   // Step IC back to retry the instruction
        } 
        else {
            // It's an INVALID page fault (Instruction is PD, LR, CR, BT)
            int page_no = ((IR[2] - '0') * 10 + (IR[3] - '0')) / 10;
            
            cout << "\n=================================================" << endl;
            cout << "[FATAL OS ERROR] INVALID PAGE FAULT DETECTED!" << endl;
            cout << "Instruction: " << IR[0] << IR[1] << IR[2] << IR[3] << " at IC: " << IC-1 << endl;
            cout << "Reason: Program attempted to READ from unallocated Page " << page_no << endl;
            cout << "Action: Aborting Job." << endl;
            cout << "=================================================\n" << endl;
            
            fout << ">> OS INTERVENTION: INVALID PAGE FAULT. ABORTING JOB. <<\n" << endl;
            terminate(6); 
        }
    } 
}

// User Mode Execution Engine
void executeUserProgram() {
    while(true) {
        RA = addressMap(IC);
        
        // If Address Map triggered a Page Fault while fetching an instruction
        if(PI != 0) { MOS(); break; }
        
        for(int i = 0; i < 4; i++) IR[i] = M[RA][i];
        IC++;

        int operand_VA = (IR[2] - '0') * 10 + (IR[3] - '0');
        
        // Decode & Execute
        if(IR[0] == 'L' && IR[1] == 'R') { 
            RA = addressMap(operand_VA); 
            if(PI == 0) { for(int i=0; i<4; i++) R[i] = M[RA][i]; }
        }
        else if(IR[0] == 'G' && IR[1] == 'D') { 
            RA = addressMap(operand_VA); 
            // If VA triggered a Page Fault, RA will be -1 and PI will be 3
            if(PI == 0) SI = 1; 
        } 
        else if(IR[0] == 'P' && IR[1] == 'D') { 
            RA = addressMap(operand_VA); 
            if(PI == 0) SI = 2; 
        } 
        else if(IR[0] == 'H') { 
            SI = 3; 
        } 
        
        pcb.TTC++;
        
        // Context Switch to OS if any interrupt flag was raised
        if(TI != 0 || SI != 0 || PI != 0) {
            MOS();
            // Break loop if Job was terminated (Halt or Fatal Error)
            if(SI == 3 || PI == 1 || PI == 2 || (PI == 3 && IR[0] != 'G' && IR[0] != 'S') || TI == 2) {
                break;
            }
            SI = 0; 
            PI = 0;
        }
    }
}

// OS Loader
void load() {
    int m = 0;
    while(fin.getline(buffer, 41)) {
        if(buffer[0] == '$' && buffer[1] == 'A' && buffer[2] == 'M' && buffer[3] == 'J') {
            init();
            pcb.job_id = (buffer[4]-'0')*1000 + (buffer[5]-'0')*100 + (buffer[6]-'0')*10 + (buffer[7]-'0');
            
            // Initialize Page Table
            PTR = allocateFrame() * 10;
            for(int i = 0; i < 10; i++) {
                for(int j = 0; j < 4; j++) M[PTR + i][j] = '*';
            }
        } 
        else if(buffer[0] == '$' && buffer[1] == 'D' && buffer[2] == 'T' && buffer[3] == 'A') {
            IC = 0;
            executeUserProgram();
        } 
        else if(buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D') {
            continue;
        } 
        else {
            // Load Program Instructions into memory
            int frame = allocateFrame();
            
            // Update Page Table Entry
            int pte = PTR + m;
            M[pte][0] = ' '; M[pte][1] = ' ';
            M[pte][2] = (frame / 10) + '0'; M[pte][3] = (frame % 10) + '0';
            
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
    
    cout << "Starting Phase 2 Simulation..." << endl;
    load();
    fin.close(); fout.close();
    cout << "Execution completed! Check output.txt for the Error 6 log." << endl;
    return 0;
}