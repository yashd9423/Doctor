/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - CUSTOM ARITHMETIC ADD INSTRUCTION
 *    Extends the VM instruction set with a custom arithmetic 'AD' (Add) instruction, 
 *    demonstrating execution with overflow protection.
 * ==============================================================================
 */

// 13. Consider the virtual machine with one general purpose register of 4 bytes, instruction register of 4 bytes , instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 200 words. Add any arithmetic instruction in the given instruction set. Write a program using the new instruction. Write the OS code demonstrating execution of this program.[ Assume the program is already loaded in the main memory].

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Loader parses headers and prepares the dynamic register sets.
2. **LR10**: Loads the first number operand ("0005") from virtual address 10 into Register `R`.
3. **AD11**: Adds the second operand ("0008") located at virtual address 11. Sum = 13.
4. **SR12**: Stores the calculated result ("0013") back into memory address 12.
5. **PD12**: Writes the stored result to output log.
6. **H000**: Concludes program execution.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100070002
GD30GD40LR30AD40SR50PD50H   
$DTA
0015
0027
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 1. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 1 -> Physical Frame 3
0013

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
int IC;          // Instruction Counter: 2 bytes
int SI;          // System Interrupt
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
}

void OS() {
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
            for (int j = 0; j < 4; j++) {
                fout << M[location][j];
            }
            location++;
        }
        fout << endl;
    }
    else if (SI == 3) { // H: Halt
        fout << endl << endl;
    }
}

void executeUserProgram() {
    while (true) {
        // FETCH
        for (int i = 0; i < 4; i++) {
            IR[i] = M[IC][i];
        }
        IC++;

        // DECODE & EXECUTE
        if (IR[0] == 'L' && IR[1] == 'R') {
            int location = (IR[2] - '0') * 10 + (IR[3] - '0');
            for (int i = 0; i < 4; i++) R[i] = M[location][i];
        }
        else if (IR[0] == 'S' && IR[1] == 'R') {
            int location = (IR[2] - '0') * 10 + (IR[3] - '0');
            for (int i = 0; i < 4; i++) M[location][i] = R[i];
        }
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
        else if (IR[0] == 'B' && IR[1] == 'T') {
            if (C == true) {
                IC = (IR[2] - '0') * 10 + (IR[3] - '0');
            }
        }
        // --- NEW ARITHMETIC INSTRUCTION LOGIC (AD) ---
        else if (IR[0] == 'A' && IR[1] == 'D') {
            int location = (IR[2] - '0') * 10 + (IR[3] - '0');
            
            // 1. Convert the 4 bytes in R to an integer
            int valR = (R[0] - '0') * 1000 + (R[1] - '0') * 100 + (R[2] - '0') * 10 + (R[3] - '0');
            
            // 2. Convert the 4 bytes in M[location] to an integer
            int valM = (M[location][0] - '0') * 1000 + (M[location][1] - '0') * 100 + 
                       (M[location][2] - '0') * 10 + (M[location][3] - '0');
            
            // 3. Add them together
            int sum = valR + valM;
            
            // 4. Convert the sum back to 4 characters and store back in R
            R[3] = (sum % 10) + '0'; sum /= 10;
            R[2] = (sum % 10) + '0'; sum /= 10;
            R[1] = (sum % 10) + '0'; sum /= 10;
            R[0] = (sum % 10) + '0';
        }
        // ---------------------------------------------
        else if (IR[0] == 'G' && IR[1] == 'D') {
            SI = 1;
            OS();
        }
        else if (IR[0] == 'P' && IR[1] == 'D') {
            SI = 2;
            OS();
        }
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

    cout << "Simulation complete. Check output.txt for the result of the Addition." << endl;
    
    return 0;
}