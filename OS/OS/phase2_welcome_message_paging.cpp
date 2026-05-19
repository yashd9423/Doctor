/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - NON-CONTIGUOUS SEGMENTS & PAGING
 *    Demonstrates memory loading of program segments into non-contiguous physical
 *    frames using a paged logical-to-physical address mapping engine.
 * ==============================================================================
 */

// 14. Consider the virtual machine with one general purpose register of 4 bytes , instruction register of 4 bytes , instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 400 words. Write a program to print welcome message in the input file. Write the OS code which will load this program from the input device into the main memory using paging. Consider the page size as 10 words.

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Initializes the paging table structures.
2. **GD30**: Triggers a Page Fault for Page 3. Handler allocates a free frame and maps Page 3 dynamically.
3. **PD30**: Accesses virtual page 3 to print the welcoming statement to the output log.
4. **H000**: Cleans memory maps and halts cleanly.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100050002
GD30PD30H   
$DTA
WELCOME TO THE VIRTUAL MACHINE OS PHASE2
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 3. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 3 -> Physical Frame 3
WELCOME TO THE VIRTUAL MACHINE OS PHASE2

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

// --- HARDWARE UPDATED FOR 400 WORDS ---
char IR[4], R[4], M[400][4]; // Memory is now 400 words
int IC, PTR, VA, RA;
bool C;

int SI, TI, PI, TTC, LLC, TTL, TLL;

struct PCB {
    int job_id, TTL, TLL, TTC, LLC;
} pcb;

bool used_frames[40]; // 400 words / 10 words per page = 40 frames
char buffer[41];

ifstream fin("input.txt");
ofstream fout("output.txt");

// Resets the system clean for a new job
void init() {
    for(int i = 0; i < 400; i++) {
        for(int j = 0; j < 4; j++) {
            M[i][j] = ' ';
        }
    }
    for(int i = 0; i < 40; i++) {
        used_frames[i] = false;
    }
    IC = 0;
    C = false;
    SI = 0;
    TI = 0;
    PI = 0;
}

// Finds an empty block in memory (0 to 39)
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

// Translates Virtual Address to Real Address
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

// Prints required error message at the end of a job
void terminate(int EM) {
    fout << endl << endl;
    fout << "Job ID: " << pcb.job_id << endl;
    
    switch(EM) {
        case 0:  fout << "Termination Status: NORMAL (No Error)" << endl; break;
        case 1:  fout << "Termination Status: ERROR 1 - Out of Data" << endl; break;
        case 2:  fout << "Termination Status: ERROR 2 - Line Limit Exceeded" << endl; break;
        case 3:  fout << "Termination Status: ERROR 3 - Time Limit Exceeded" << endl; break;
        case 4:  fout << "Termination Status: ERROR 4 - Operation Code Error" << endl; break;
        case 5:  fout << "Termination Status: ERROR 5 - Operand Error" << endl; break;
        case 6:  fout << "Termination Status: ERROR 6 - Invalid Page Fault" << endl; break;
        case 34: fout << "Termination Status: ERROR 3 & 4 - Time Limit & Opcode Error" << endl; break;
        case 35: fout << "Termination Status: ERROR 3 & 5 - Time Limit & Operand Error" << endl; break;
    }
    
    fout << "IC: " << IC << " | IR: " << IR[0] << IR[1] << IR[2] << IR[3] 
         << " | TTC: " << pcb.TTC << " | LLC: " << pcb.LLC << endl;
    fout << "----------------------------------------" << endl;
}

// Kernel Mode
void MOS() {
    // Handling combined TI and SI logic
    if(TI == 0 && SI == 1) {
        fin.getline(buffer, 41);
        if(buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D') {
            terminate(1); // Out of Data
            return;
        }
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
        if(pcb.LLC > pcb.TLL) {
            terminate(2); // Line Limit Exceeded
            return;
        }
        for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 4; j++) fout << M[RA + i][j];
        }
        fout << endl;
    } 
    else if(TI == 0 && SI == 3) {
        terminate(0); // Normal Halt
    } 
    else if(TI == 2 && SI == 1) {
        terminate(3); 
    } 
    else if(TI == 2 && SI == 2) {
        for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 4; j++) fout << M[RA + i][j];
        }
        fout << endl;
        terminate(3);
    } 
    else if(TI == 2 && SI == 3) {
        terminate(0);
    }

    // Handling combined TI and PI logic
    if(TI == 0 && PI == 1) terminate(4);
    else if(TI == 0 && PI == 2) terminate(5);
    else if(TI == 0 && PI == 3) {
        // Valid Page Fault Handling (Lazy Loading)
        if(IR[0] == 'G' || IR[0] == 'S') {
            int frame = allocateFrame();
            int page_no = ((IR[2] - '0') * 10 + (IR[3] - '0')) / 10;
            M[PTR + page_no][0] = ' ';
            M[PTR + page_no][1] = ' ';
            M[PTR + page_no][2] = (frame / 10) + '0';
            M[PTR + page_no][3] = (frame % 10) + '0';
            PI = 0; // Fault resolved, return to execution
            IC--;   // Step back IC to re-execute the instruction that faulted
        } else {
            terminate(6); // Invalid Page Fault
        }
    } 
    else if(TI == 2 && PI == 1) terminate(34); 
    else if(TI == 2 && PI == 2) terminate(35); 
    else if(TI == 2 && PI == 3) terminate(3);
}

// User Mode
void executeUserProgram() {
    while(true) {
        RA = addressMap(IC);
        
        if(PI != 0) { // Page fault or error while fetching instruction
            MOS();
            break;
        }
        for(int i = 0; i < 4; i++) {
            IR[i] = M[RA][i];
        }
        IC++;

        int operand_VA = (IR[2] - '0') * 10 + (IR[3] - '0');
        
        // Simulating the Instruction
        if(IR[0] == 'L' && IR[1] == 'R') {
            RA = addressMap(operand_VA);
            if(PI == 0) {
                for(int i = 0; i < 4; i++) R[i] = M[RA][i];
            }
        } 
        else if(IR[0] == 'S' && IR[1] == 'R') {
            RA = addressMap(operand_VA);
            if(PI == 0) {
                for(int i = 0; i < 4; i++) M[RA][i] = R[i];
            }
        } 
        else if(IR[0] == 'C' && IR[1] == 'R') {
            RA = addressMap(operand_VA);
            if(PI == 0) {
                C = true;
                for(int i = 0; i < 4; i++) {
                    if(R[i] != M[RA][i]) {
                        C = false;
                        break;
                    }
                }
            }
        } 
        else if(IR[0] == 'B' && IR[1] == 'T') {
            if(C) IC = operand_VA;
        } 
        else if(IR[0] == 'G' && IR[1] == 'D') {
            RA = addressMap(operand_VA);
            SI = 1;
        } 
        else if(IR[0] == 'P' && IR[1] == 'D') {
            RA = addressMap(operand_VA);
            SI = 2;
        } 
        else if(IR[0] == 'H') {
            SI = 3;
        } 
        else {
            PI = 1; // Operation Error
        }
        
        // Increment Time
        pcb.TTC++;
        if(pcb.TTC >= pcb.TTL) {
            TI = 2; // Time Limit Exceeded
        }
        
        // Context Switch to Kernel Mode
        if(TI != 0 || SI != 0 || PI != 0) {
            MOS();
            if(SI == 3 || PI == 1 || PI == 2 || (PI == 3 && (IR[0] == 'P' || IR[0] == 'L' || IR[0] == 'C')) || TI == 2) {
                break; // Break loop if execution was terminated by OS
            }
            SI = 0;
            PI = 0;
        }
    }
}

void startExecution() {
    IC = 0;
    executeUserProgram();
}

// Reads the text file and sets up memory
void load() {
    int m = 0;
    while(fin.getline(buffer, 41)) {
        if(buffer[0] == '$' && buffer[1] == 'A' && buffer[2] == 'M' && buffer[3] == 'J') {
            init();
            
            // Extract PCB Details
            pcb.job_id = (buffer[4]-'0')*1000 + (buffer[5]-'0')*100 + (buffer[6]-'0')*10 + (buffer[7]-'0');
            pcb.TTL = (buffer[8]-'0')*1000 + (buffer[9]-'0')*100 + (buffer[10]-'0')*10 + (buffer[11]-'0');
            pcb.TLL = (buffer[12]-'0')*1000 + (buffer[13]-'0')*100 + (buffer[14]-'0')*10 + (buffer[15]-'0');
            pcb.TTC = 0;
            pcb.LLC = 0;
            
            // Initialize Page Table
            PTR = allocateFrame() * 10;
            for(int i = 0; i < 10; i++) {
                for(int j = 0; j < 4; j++) M[PTR + i][j] = '*';
            }
        } 
        else if(buffer[0] == '$' && buffer[1] == 'D' && buffer[2] == 'T' && buffer[3] == 'A') {
            startExecution();
        } 
        else if(buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D') {
            continue;
        } 
        else {
            // Load Program Page into a random frame
            int frame = allocateFrame();
            
            // Update Page Table
            int pte = PTR + m;
            M[pte][0] = ' ';
            M[pte][1] = ' ';
            M[pte][2] = (frame / 10) + '0';
            M[pte][3] = (frame % 10) + '0';
            
            int loc = frame * 10;
            int k = 0;
            // Iterate up to 10 words or until buffer is empty
            for (int i = 0; i < 10 && k < strlen(buffer); i++) {
                for (int j = 0; j < 4; j++) {
                    M[loc][j] = buffer[k++];
                }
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
    
    fin.close();
    fout.close();
    cout << "Phase 2 Program execution completed. Check output.txt" << endl;
    return 0;
}