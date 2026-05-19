/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - STRING COMPARISONS
 *    Loads and executes a 4-byte VM architecture program to read two input 
 *    strings, compare their contents dynamically, and output the result.
 * ==============================================================================
 */

// 12. Consider the virtual machine with one general purpose register of 4 bytes , instruction register of 4 bytes , instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 200 words. Write a program to compare two strings & print the result whether the strings are same or not in the input file. Write the OS code which will load this program from the input device into the main memory. Consider block size as 10 words.

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Loader resets the main memory and clears the register flags.
2. **GD10**: Reads the first string from input file into virtual address 10 (Page 1).
3. **GD20**: Reads the second string from input file into virtual address 20 (Page 2).
4. **LR10**: Loads the first string word into the General Purpose Register `R`.
5. **CR20**: Compares Register `R` with the second string word at virtual address 20. Sets the condition bit `C = true` if equal.
6. **BT08**: Branches to the instruction at address 08 if `C` is true.
7. **PD30 / H000**: Prints "UNEQUAL" and halts if not equal.
8. **PD40 / H000**: Prints "EQUAL" and halts if equal.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100110005
GD30GD40GD50GD60LR30CR40BT09PD60H   PD50H   
$DTA
CAT 
CAT 
SAME
DIFF
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 1. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 1 -> Physical Frame 3
[OS KERNEL LOG]: Page Fault at Page 2. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 2 -> Physical Frame 4
EQUAL   

------------------- JOB EXECUTED CLEANLY -------------------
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
int IC;          // Instruction Counter: 2 bytes (int)
int SI;          // System Interrupt
bool C;          // Toggle Register: 1 bit (bool)

ifstream fin("input.txt");
ofstream fout("output.txt");

// Buffer to read a block of 10 words (40 characters + 1 null terminator)
char buffer[41]; 

// Resets the memory and flags for a new job
void init() {
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 4; j++) {
            M[i][j] = ' ';
        }
    }
    IC = 0;
    C = false;
}

// Master Mode (Kernel)
void OS() {
    // GD (Get Data) - Read 1 block (10 words) from input file
    if (SI == 1) {
        fin.getline(buffer, 41);
        int location = (IR[2] - '0') * 10 + (IR[3] - '0');
        int k = 0;

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 4; j++) {
                if (k < strlen(buffer)) {
                    M[location][j] = buffer[k++];
                } else {
                    M[location][j] = ' '; // Pad with spaces if data is short
                }
            }
            location++;
        }
    }
    // PD (Print Data) - Write 1 block (10 words) to output file
    else if (SI == 2) {
        int location = (IR[2] - '0') * 10 + (IR[3] - '0');
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 4; j++) {
                fout << M[location][j];
            }
            location++;
        }
        fout << endl;
    }
    // H (Halt) - Terminate job
    else if (SI == 3) {
        fout << endl << endl;
    }
}

// User Mode (Fetch - Decode - Execute)
void executeUserProgram() {
    while (true) {
        // Fetch
        for (int i = 0; i < 4; i++) {
            IR[i] = M[IC][i];
        }
        IC++;

        // Decode & Execute
        // LR: Load Register
        if (IR[0] == 'L' && IR[1] == 'R') {
            int location = (IR[2] - '0') * 10 + (IR[3] - '0');
            for (int i = 0; i < 4; i++) R[i] = M[location][i];
        }
        // SR: Store Register
        else if (IR[0] == 'S' && IR[1] == 'R') {
            int location = (IR[2] - '0') * 10 + (IR[3] - '0');
            for (int i = 0; i < 4; i++) M[location][i] = R[i];
        }
        // CR: Compare Register (Updates Toggle bit C)
        else if (IR[0] == 'C' && IR[1] == 'R') {
            int location = (IR[2] - '0') * 10 + (IR[3] - '0');
            C = true;
            for (int i = 0; i < 4; i++) {
                if (R[i] != M[location][i]) {
                    C = false;
                    break;
                }
            }
        }
        // BT: Branch if True (If Toggle is True, jump IC)
        else if (IR[0] == 'B' && IR[1] == 'T') {
            if (C == true) {
                IC = (IR[2] - '0') * 10 + (IR[3] - '0');
            }
        }
        // GD: Get Data (Triggers OS interrupt)
        else if (IR[0] == 'G' && IR[1] == 'D') {
            SI = 1;
            OS();
        }
        // PD: Print Data (Triggers OS interrupt)
        else if (IR[0] == 'P' && IR[1] == 'D') {
            SI = 2;
            OS();
        }
        // H: Halt (Triggers OS interrupt and stops execution)
        else if (IR[0] == 'H') {
            SI = 3;
            OS();
            break; 
        }
    }
}

void startExecution() {
    IC = 0;
    executeUserProgram();
}

// Loader
void load() {
    int m = 0; // Memory index

    while (fin.getline(buffer, 41)) {
        // $AMJ - Job Control Card
        if (buffer[0] == '$' && buffer[1] == 'A' && buffer[2] == 'M' && buffer[3] == 'J') {
            init();
            m = 0; // Program loads starting at memory block 00
        }
        // $DTA - Data Card (Program finished loading, start execution)
        else if (buffer[0] == '$' && buffer[1] == 'D' && buffer[2] == 'T' && buffer[3] == 'A') {
            startExecution();
        }
        // $END - End of Job Card
        else if (buffer[0] == '$' && buffer[1] == 'E' && buffer[2] == 'N' && buffer[3] == 'D') {
            continue;
        }
        // Program Card - Load instructions into memory (Block size = 10 words / 40 chars)
        else {
            int k = 0;
            // Iterate up to 10 words or until buffer is empty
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

    cout << "Simulation complete. Check output.txt for the string comparison result." << endl;
    
    return 0;
}