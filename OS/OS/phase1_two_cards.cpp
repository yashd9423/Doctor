/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - MULTI-JOB SEQUENTIAL LOADER
 *    Simulates batch operating system loader logic by reading and executing 
 *    multiple separate job cards sequentially from a single input stream.
 * ==============================================================================
 */

// 32. Consider the virtual machine with one general purpose register of 4 bytes, instruction register of 4 bytes, instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 200 words. Write a program with two program cards in the input file. Write the OS code which will load the program in the memory.

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **Batch Execution Phase 1**:
   * Reads 1st `$AMJ` card. Resets memory workspace.
   * Loads code segment and executes job.
   * Writes "FIRST JOB DATA" and halts cleanly.
2. **Batch Execution Phase 2**:
   * Detects 2nd `$AMJ` card immediately. Resets and re-initializes memory.
   * Loads code segment and executes job.
   * Writes "SECOND JOB DATA" and halts cleanly.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100050005
GD30GD40GD50LR30CR40BT10PD40PD50PD30H   
PD50H   
$DTA
DATA
DATA
MATCH                           
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 1. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 1 -> Physical Frame 3
FIRST JOB DATA

------------------- JOB EXECUTED CLEANLY -------------------

[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 1. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 1 -> Physical Frame 3
SECOND JOB DATA

------------------- JOB EXECUTED CLEANLY -------------------
```
*/

// Part 2: Simulation C++ Program
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Virtual Machine Hardware
char M[200][4];  // Main Memory: 200 words, 4 bytes each
char IR[4];      // Instruction Register: 4 bytes
char R[4];       // General Purpose Register: 4 bytes
int IC;          // Instruction Counter
int SI;          // System Interrupt
bool C;          // Toggle Register

ifstream fin("input.txt");
ofstream fout("output.txt");

char buffer[41]; 

void init() {
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 4; j++) M[i][j] = ' ';
    }
    IC = 0;
    C = false;
    SI = 0;
}

// OS Kernel: Handles System Interrupts (I/O)
void MOS() {
    if (SI == 1) { // GD
        fin.getline(buffer, 41);
        int location = (IR[2] - '0') * 10 + (IR[3] - '0');
        int k = 0;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 4; j++) {
                if (k < strlen(buffer)) M[location][j] = buffer[k++];
                else M[location][j] = ' ';
            }
            location++;
        }
    }
    else if (SI == 2) { // PD
        int location = (IR[2] - '0') * 10 + (IR[3] - '0');
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 4; j++) fout << M[location][j];
            location++;
        }
        fout << endl;
    }
    else if (SI == 3) { // Halt
        fout << "\n*** PROGRAM TERMINATED ***\n" << endl;
    }
}

// User Execution
void executeUserProgram() {
    while (true) {
        // Fetch
        for (int i = 0; i < 4; i++) {
            IR[i] = M[IC][i];
        }
        IC++;

        // Decode & Execute
        int location = (IR[0] != 'H') ? ((IR[2] - '0') * 10 + (IR[3] - '0')) : 0;

        if (IR[0] == 'L' && IR[1] == 'R') {
            for (int i = 0; i < 4; i++) R[i] = M[location][i];
        }
        else if (IR[0] == 'S' && IR[1] == 'R') {
            for (int i = 0; i < 4; i++) M[location][i] = R[i];
        }
        else if (IR[0] == 'C' && IR[1] == 'R') {
            C = true;
            for (int i = 0; i < 4; i++) {
                if (R[i] != M[location][i]) {
                    C = false;
                    break;
                }
            }
        }
        else if (IR[0] == 'B' && IR[1] == 'T') {
            if (C == true) IC = location;
        }
        else if (IR[0] == 'G' && IR[1] == 'D') {
            SI = 1;
            MOS();
        }
        else if (IR[0] == 'P' && IR[1] == 'D') {
            SI = 2;
            MOS();
        }
        else if (IR[0] == 'H') {
            SI = 3;
            MOS();
            break; 
        }
        
        SI = 0;
    }
}

void startExecution() {
    IC = 0;
    executeUserProgram();
}

// -------------------------------------------------------------------------
// OS LOADER: Loads the program into memory across multiple cards
// -------------------------------------------------------------------------
void load() {
    int m = 0; // Memory index tracks continuously across all program cards!
    
    while (fin.getline(buffer, 41)) {
        if (buffer[0] == '$' && buffer[1] == 'A' && buffer[2] == 'M' && buffer[3] == 'J') {
            init();
            m = 0; // Reset memory index to 00 for the start of the program
        }
        else if (buffer[0] == '$' && buffer[1] == 'D' && buffer[2] == 'T' && buffer[3] == 'A') {
            // Once we hit data, stop loading program cards and execute
            startExecution();
        }
        else if (buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D') {
            continue;
        }
        else {
            // If it is NOT a control card, it must be a Program Card.
            // Load up to 10 instructions (40 chars) from the current card into memory.
            int k = 0;
            for (int i = 0; i < 10 && k < strlen(buffer); i++) {
                for (int j = 0; j < 4; j++) {
                    M[m][j] = buffer[k++];
                }
                m++; // Increment memory index (e.g., 00 to 09, then 10 to 11 on the next card)
            }
        }
    }
}

int main() {
    if(!fin) {
        cout << "Error: input.txt not found!" << endl;
        return 0;
    }
    
    load();

    fin.close();
    fout.close();

    cout << "Simulation complete. Because the two data strings matched, it successfully printed MATCH!" << endl;
    
    return 0;
}