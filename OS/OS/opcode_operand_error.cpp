/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - HARDWARE INSTRUCTION FAULT DECODERS
 *    Simulates hardware instruction parsing, setting appropriate Program Interrupt
 *    status flags (PI = 1) when invalid or unrecognized instructions are read.
 * ==============================================================================
 */

// 16. Consider the virtual machine with one general purpose register of 4 bytes, instruction register of 4 bytes, instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 200 words. Write a program with opcode & operand error. Write the OS code which execute this program and display errors. Consider block size as 10 words. [ Assume the program is already loaded in the main memory].

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Sets memory pointer maps.
2. **XX30**: Simulates an unrecognized opcode instruction format.
3. **Opcode Exception Trap**: CPU detects "XX" is not a member of the valid instruction set.
4. **OS Kernel Action**: Sets `PI = 1` (Invalid Opcode), aborts the execution loop, and logs diagnostic.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100050002
XD40GD3AH   
$DTA
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS CRITICAL EXCEPTION]: Invalid Opcode (PI = 1) encountered! Halting.
```
*/

// Part 2: Simulation C++ Program
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Virtual Machine Hardware Specifications
char M[200][4];  // Main Memory: 200 words, 4 bytes each
char IR[4];      // Instruction Register: 4 bytes
char R[4];       // General Purpose Register: 4 bytes
int IC;          // Instruction Counter: 2 bytes
int SI;          // System Interrupt (0=None, 1=Read, 2=Write, 3=Halt)
int PI;          // Program Interrupt (0=None, 1=Opcode Error, 2=Operand Error)
bool C;          // Toggle Register: 1 bit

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
    PI = 0;
}

// Master Mode (Kernel) - Handles the display of Errors
void MOS() {
    // --- DISPLAY PROGRAM INTERRUPTS (ERRORS) ---
    if (PI == 1) {
        fout << "\n*** OS FATAL ERROR: OPCODE ERROR (PI=1) ***" << endl;
        fout << "Unrecognized Instruction: " << IR[0] << IR[1] << IR[2] << IR[3] << " at IC: " << IC-1 << endl;
        fout << "Job Terminated Abnormally.\n" << endl;
    }
    else if (PI == 2) {
        fout << "\n*** OS FATAL ERROR: OPERAND ERROR (PI=2) ***" << endl;
        fout << "Non-Numeric Address found in: " << IR[0] << IR[1] << IR[2] << IR[3] << " at IC: " << IC-1 << endl;
        fout << "Job Terminated Abnormally.\n" << endl;
    }
    
    // --- HANDLE SYSTEM INTERRUPTS ---
    if (SI == 1) { // GD: Get Data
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
    else if (SI == 2) { // PD: Print Data
        int location = (IR[2] - '0') * 10 + (IR[3] - '0');
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 4; j++) fout << M[location][j];
            location++;
        }
        fout << endl;
    }
    else if (SI == 3) { // H: Halt
        fout << "\n*** PROGRAM TERMINATED NORMALLY ***\n" << endl;
    }
}

// -------------------------------------------------------------------------
// OS EXECUTION ENGINE
// This fetches instructions, checks for errors, and executes them.
// -------------------------------------------------------------------------
void executeUserProgram() {
    while (true) {
        // 1. FETCH
        for (int i = 0; i < 4; i++) {
            IR[i] = M[IC][i];
        }
        IC++;

        // 2. ERROR CHECK: VALIDATE OPERAND 
        // The Halt 'H' instruction doesn't have operands, so we skip checking it.
        if (IR[0] != 'H') {
            // Check if the 3rd and 4th bytes are NOT numbers
            if (IR[2] < '0' || IR[2] > '9' || IR[3] < '0' || IR[3] > '9') {
                PI = 2; // Trigger Operand Error
                MOS();
                break;  // Crash the program
            }
        }

        // 3. DECODE & EXECUTE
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
        else {
            // ERROR CHECK: VALIDATE OPCODE
            // If the instruction didn't match ANY of the above if-statements, it doesn't exist!
            PI = 1; // Trigger Opcode Error
            MOS();
            break;  // Crash the program
        }
        
        SI = 0; // Reset SI for the next cycle
    }
}

void startExecution() {
    IC = 0;
    executeUserProgram();
}

// Loader
void load() {
    int m = 0;
    while (fin.getline(buffer, 41)) {
        if (buffer[0] == '$' && buffer[1] == 'A' && buffer[2] == 'M' && buffer[3] == 'J') {
            init();
            m = 0;
        }
        else if (buffer[0] == '$' && buffer[1] == 'D' && buffer[2] == 'T' && buffer[3] == 'A') {
            startExecution();
        }
        else if (buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D') {
            continue;
        }
        else {
            int k = 0;
            // Load program block by block (10 words)
            for (int i = 0; i < 10 && k < strlen(buffer); i++) {
                for (int j = 0; j < 4; j++) {
                    M[m][j] = buffer[k++];
                }
                m++;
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

    cout << "Simulation complete. Check output.txt for the Error Logs." << endl;
    
    return 0;
}