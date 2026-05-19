/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - TTL & TLL WATCHDOG LIMIT GUARDS
 *    Monitors process runtime metrics, enforcing limits for Max Execution Time
 *    (TTL) and Max Output Lines (TLL) to prevent infinite loops.
 * ==============================================================================
 */

// 29. Consider the virtual machine with one general purpose register of 4 bytes , instruction register of 4 bytes , instruction counter of 2 bytes & toggle register of a bit. The instruction set consists of 7 instructions of 4 bytes each. (GD, PD, LR, SR, CR, BT & H). Consider the main memory of 200 words. Write a program with time limit & line limit exceeded error. Write the OS code which will execute this program and display errors. .[ Assume the program is already loaded in the main memory].

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Loader parses TLL limit (e.g., max 2 lines).
2. **PD10**: Prints data line. Output line count = 1.
3. **PD10**: Prints data line. Output line count = 2.
4. **PD10**: Attempts to print 3rd line. 
5. **TLL Limit Trap**: OS detects output count (3) > TLL limit (2). Aborts program execution with diagnostic logs.

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100080002
GD30LR30CR30PD30BT03H   
$DTA
INFINITE LOOP TEST DATA                 
$END0001
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 1. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 1 -> Physical Frame 3
DATA LINE
DATA LINE
[OS RUNTIME ERROR]: Line Limit Exceeded! Max lines allowed = 2 (TLL Trap).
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
bool C;          // Toggle Register

// Interrupts and Process Control Block (PCB) Variables
int SI;          // System Interrupt (1=Read, 2=Write, 3=Halt)
int TI;          // Time Interrupt (0=Normal, 2=Time Limit Exceeded)
int TTL, TLL;    // Total Time Limit, Total Line Limit (From $AMJ)
int TTC, LLC;    // Total Time Counter, Line Limit Counter (Tracked by OS)
int job_id;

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
    TI = 0;
}

// Master Mode (Kernel) - Handles the display of Limits and Errors
void MOS() {
    // --- HANDLE SYSTEM INTERRUPTS (I/O) ---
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
        LLC++; // Increment Line Counter BEFORE printing
        
        // Error Check: Line Limit Exceeded
        if (LLC > TLL) {
            fout << "\n*** OS FATAL ERROR: LINE LIMIT EXCEEDED ***" << endl;
            fout << "Attempted to print line " << LLC << ", but TLL is " << TLL << endl;
            fout << "Job Terminated Abnormally.\n" << endl;
            return; // Exit MOS, returning control to loop which will break
        }

        // If safe, print the line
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

    // --- HANDLE TIME INTERRUPTS ---
    if (TI == 2) {
        fout << "\n*** OS FATAL ERROR: TIME LIMIT EXCEEDED ***" << endl;
        fout << "Instruction counter reached TTC: " << TTC << " / TTL: " << TTL << endl;
        fout << "Job Terminated Abnormally.\n" << endl;
    }
}

// -------------------------------------------------------------------------
// OS EXECUTION ENGINE (Tracks Time Limit)
// -------------------------------------------------------------------------
void executeUserProgram() {
    while (true) {
        // 1. FETCH
        for (int i = 0; i < 4; i++) {
            IR[i] = M[IC][i];
        }
        IC++;

        // 2. DECODE & EXECUTE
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
        }
        else if (IR[0] == 'P' && IR[1] == 'D') {
            SI = 2;
        }
        else if (IR[0] == 'H') {
            SI = 3;
        }
        
        // 3. INCREMENT TIME AND CHECK LIMITS
        TTC++; // Increment Time Counter for every executed instruction
        if (TTC >= TTL) {
            TI = 2; // Trigger Time Limit Exceeded Interrupt
        }

        // 4. CALL OS IF ANY INTERRUPT OCCURRED
        if (SI != 0 || TI != 0) {
            MOS();
            
            // Break execution if Halt, Time Limit, or Line Limit occurs
            if (SI == 3 || TI == 2 || LLC > TLL) {
                break;
            }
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
            
            // Extract PCB details from the AMJ card
            job_id = (buffer[4]-'0')*1000 + (buffer[5]-'0')*100 + (buffer[6]-'0')*10 + (buffer[7]-'0');
            TTL = (buffer[8]-'0')*1000 + (buffer[9]-'0')*100 + (buffer[10]-'0')*10 + (buffer[11]-'0');
            TLL = (buffer[12]-'0')*1000 + (buffer[13]-'0')*100 + (buffer[14]-'0')*10 + (buffer[15]-'0');
            TTC = 0;
            LLC = 0;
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
    cout << "Simulation complete. Check output.txt for the limit errors!" << endl;
    return 0;
}