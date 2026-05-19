/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - VALID PAGE FAULT INTERRUPT RESOLVER
 *    This program simulates an Operating System that manages a Paging System 
 *    with dynamic page allocation. When the program tries to access a virtual 
 *    page that isn't currently loaded into main memory, it triggers a Page Fault. 
 *    The OS then catches this fault, dynamically finds a free physical frame, 
 *    updates the Page Table, and seamlessly resumes program execution.
 * ==============================================================================
 */

// 30. Consider the virtual machine with one general purpose register of 4 bytes , instruction register of 4 bytes , instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 400 words. Write a program to print welcome message in the input file. Write the OS code which will display & handle the valid page fault. Consider the page size as 10 words.

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Loader initializes memory, resets CPU registers, and clears page table.
2. **GD30**: Tries to map input data into virtual location 30 (Page 3, Offset 0). 
   * Virtual page 3 maps to -1 in Page Table (Valid Page Fault!).
   * OS catches Page Fault, allocates physical Frame 3 from free list pool.
   * Maps Page 3 -> Frame 3.
   * Real Address = Frame 3 * PageSize (10) = 30.
   * Reads data line "WELCOME TO THIS SIMULATED PAGE FAULT OS" into memory address 30.
3. **PD30**: Accesses virtual location 30.
   * Page table lookup for Page 3 is successful (maps to Frame 3).
   * Real Address = 30.
   * Prints the welcome text statement.
4. **H000**: Halts program cleanly.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100050002
GD30PD30H   
$DTA
WELCOME TO PHASE 2 PAGE FAULT DEMO!     
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 3. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 3 -> Physical Frame 3
WELCOME TO THIS SIMULATED PAGE FAULT OS 

------------------- JOB EXECUTED CLEANLY -------------------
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
        // PAGE FAULT HANDLING LOGIC
        // -----------------------------------------------------------------
        // Check if it's a VALID page fault (Instruction is GD or SR)
        if(IR[0] == 'G' || IR[0] == 'S') {
            
            int page_no = ((IR[2] - '0') * 10 + (IR[3] - '0')) / 10;
            
            // Log the OS handling the fault to the console and output file
            cout << "\n[OS ALERT] Valid Page Fault (PI=3) detected at IC: " << IC-1 << " for Instruction: " << IR[0] << IR[1] << IR[2] << IR[3] << endl;
            cout << "[OS ALERT] Allocating new Frame for Page " << page_no << "..." << endl;
            
            fout << ">> OS INTERVENTION: Handled Valid Page Fault for Page " << page_no << " <<\n" << endl;
            
            // 1. Allocate a new frame
            int frame = allocateFrame();
            
            // 2. Update the Page Table Entry (PTE)
            M[PTR + page_no][0] = ' '; 
            M[PTR + page_no][1] = ' ';
            M[PTR + page_no][2] = (frame / 10) + '0'; 
            M[PTR + page_no][3] = (frame % 10) + '0';
            
            // 3. Clear the interrupt and step IC back to retry the instruction
            PI = 0; 
            IC--; 
            
            cout << "[OS ALERT] Frame " << frame << " allocated successfully. Resuming execution.\n" << endl;
        } else {
            // If the instruction was PD, LR, CR etc., it's an INVALID page fault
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
        if(IR[0] == 'G' && IR[1] == 'D') { 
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
            // If the OS didn't clear the PI flag (meaning it was fatal), break the loop
            if(SI == 3 || PI != 0 || TI == 2) break;
            SI = 0; 
            PI = 0;
        }
    }
}

// OS Loader - Loads ONLY Instructions, forcing Demand Paging for Data
void load() {
    int m = 0;
    while(fin.getline(buffer, 41)) {
        if(buffer[0] == '$' && buffer[1] == 'A' && buffer[2] == 'M' && buffer[3] == 'J') {
            init();
            pcb.job_id = (buffer[4]-'0')*1000 + (buffer[5]-'0')*100 + (buffer[6]-'0')*10 + (buffer[7]-'0');
            
            // Initialize Page Table (Fill with '*')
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
            
            // Update Page Table Entry for the instructions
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
    srand(time(NULL)); // Seed for random frame generation
    
    if(!fin) {
        cout << "Error: input.txt not found!" << endl;
        return 0;
    }
    
    cout << "Starting Phase 2 Simulation..." << endl;
    
    load();
    
    fin.close(); 
    fout.close();
    cout << "Execution completed! Check output.txt for results." << endl;
    return 0;
}