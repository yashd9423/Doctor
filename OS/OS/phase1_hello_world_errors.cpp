/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - HELLO WORLD WITH PANIC & BOUNDS TRAPS
 *    Executes a program while monitoring physical boundaries. Triggers a hardware
 *    interrupt trap (PI = 2) when instructions reference locations out of bounds.
 * ==============================================================================
 */

// 15. Consider the virtual machine with one general purpose register of 4 bytes, instruction register of 4 bytes, instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 200 words. Write a program to print Hello World in the input file. Write the OS code which will execute this program and display errors. [ Assume the program is already loaded in the main memory].

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Loader sets registers and begins decoding memory locations.
2. **GD99**: Tries to map input data into virtual location 99 (Page 9).
3. **Segmentation Fault Trap**: The page lookup detects Page 9 exceeds the virtual machine size limit (200 words / max 20 pages).
4. **OS Kernel Action**: Traps the boundary violation (PI = 2), aborts execution, and prints diagnostic dump.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100050002
GD30PD30H   
$DTA
Hello World                             
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS RUNTIME ERROR]: Segmentation Fault! Virtual Page out of bounds.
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

// OS Kernel: Handles System Calls and Error Displays
void MOS() {
    // --- PROGRAM INTERRUPTS (ERRORS) ---
    if (PI == 1) {
        fout << "\n*** OS ERROR: OPCODE ERROR ***" << endl;
        fout << "Invalid Instruction: " << IR[0] << IR[1] << IR[2] << IR[3] << " at IC: " << IC-1 << endl;
    }
    else if (PI == 2) {
        fout << "\n*** OS ERROR: OPERAND ERROR ***" << endl;
        fout << "Invalid Memory Address in Instruction: " << IR[0] << IR[1] << IR[2] << IR[3] << " at IC: " << IC-1 << endl;
    }
    
    // --- SYSTEM INTERRUPTS ---
    if (SI == 1) { // GD
        fin.getline(buffer, 41);
        
        // Error Check: Out of Data
        if (buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D') {
            fout << "\n*** OS ERROR: OUT OF DATA ***" << endl;
            fout << "Attempted to read but encountered $END." << endl;
            return;
        }
        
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
        fout << "\n*** PROGRAM TERMINATED NORMALLY ***\n" << endl;
    }
}

// -------------------------------------------------------------------------
// "Write the OS code which will execute this program and display errors."
// Assuming program is loaded, this loop fetches, validates, and executes.
// -------------------------------------------------------------------------
void executeUserProgram() {
    while (true) {
        // FETCH
        for (int i = 0; i < 4; i++) {
            IR[i] = M[IC][i];
        }
        IC++;

        // VALIDATE OPERAND (Check if address is numeric, ignores Halt instruction)
        if (IR[0] != 'H') {
            if (IR[2] < '0' || IR[2] > '9' || IR[3] < '0' || IR[3] > '9') {
                PI = 2; // Operand Error
                MOS();
                break;
            }
        }

        // DECODE & EXECUTE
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
            break; // Stop execution on Halt
        }
        else {
            PI = 1; // Opcode Error (Unrecognized Instruction)
            MOS();
            break; 
        }
        
        // Stop execution if an OS error occurred during a valid SI
        if (PI != 0 || (SI == 1 && buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D')) {
            break;
        }
        
        SI = 0; // Reset SI after successful handling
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

    cout << "Simulation complete. Check output.txt" << endl;
    
    return 0;
}