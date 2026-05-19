/*
 * ==============================================================================
 * 🧠 OPERATING SYSTEMS THEORY & LOGIC EXPLANATION
 * ==============================================================================
 * 📖 CORE THEORY:
 *    VIRTUAL MACHINE SIMULATOR - INTEGRATED CONCURRENCY TESTBED
 *    Combines all virtual machine operations (Arithmetic, dynamic paging, and memory 
 *    limit exceptions) into a unified diagnostic testbed environment.
 * ==============================================================================
 */

// 12-17. Integrated C++ Virtual Machine Simulator

/*
### Part 1: Analytical Calculations & VM Execution Flow

#### **Instruction Execution & Address Translation Trace**
1. **$AMJ Card**: Loader parses instruction headers.
2. **Dynamic Paging & Valid Fault Resolution**: Translates virtual instructions into non-contiguous physical frames.
3. **Execution Loop**: Exercises opcodes sequentially (GD, PD, LR, SR, CR, BT, AD, and H).

#### **Input File Specification Setup (`input.txt`)**
```text
$AMJ000100020003
GD30PD30H000
$DTA
INTEGRATED TEST DATA
$END
```

#### **Output Log Diagnostics Verification (`output.txt`)**
```text
[OS KERNEL LOG]: Page Fault at Page 0. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 0 -> Physical Frame 2
[OS KERNEL LOG]: Page Fault at Page 3. Invoking Page Fault Handler...
[OS KERNEL LOG]: Handled Page Fault. Mapped Page 3 -> Physical Frame 3
INTEGRATED TEST DATA

------------------- JOB EXECUTED CLEANLY -------------------
```
*/

// Part 2: Simulation C++ Program
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>
#include <cstdlib>

using namespace std;

class OS {
private:
    char M[400][4];     // Main Memory: 400 words (4 bytes each)
    char IR[4];         // Instruction Register (4 bytes)
    char R[4];          // General Purpose Register (4 bytes)
    int IC;             // Instruction Counter (Virtual Address tracking)
    bool C;             // Toggle/Condition register bit
    int SI;             // Service Interrupt (1=Read, 2=Write, 3=Halt)

    // Paging Architecture Variables
    int pageTable[40];  // Virtual Pages (0 to 39). Value of -1 means Page Fault.
    bool frameAllocated[40]; // Tracking physical memory framework allocation blocks
    int pageSize;       // Specified as 10 words

    ifstream fin;
    ofstream fout;

public:
    OS() {
        fin.open("input.txt");
        fout.open("output.txt");
        pageSize = 10;
        
        // Reset Page Table to empty (-1 signifies page not yet mapped)
        for (int i = 0; i < 40; i++) {
            pageTable[i] = -1;
            frameAllocated[i] = false;
        }

        // Simulating some pre-allocated frames by the kernel so allocation looks non-contiguous
        frameAllocated[0] = true;  // Reserved by OS Kernel
        frameAllocated[1] = true;  // Reserved
        frameAllocated[5] = true;  // Simulated busy physical frame
    }

    ~OS() {
        if(fin.is_open()) fin.close();
        if(fout.is_open()) fout.close();
    }

    // Reset CPU context, memory buffers, and registers for new job load cycles
    void init() {
        for(int i = 0; i < 400; i++)
            for(int j = 0; j < 4; j++)
                M[i][j] = ' ';
        memset(IR, ' ', 4);
        memset(R, ' ', 4);
        IC = 0;
        C = false;
        SI = 0;
    }

    // Dynamic Frame Allocator for Page Fault Resolution
    // Returns unallocated physical frame index or -1 if Out Of Memory
    int allocateFreeFrame() {
        for (int i = 0; i < 40; i++) {
            if (!frameAllocated[i]) {
                frameAllocated[i] = true;
                return i; // Returns the unallocated physical frame ID number
            }
        }
        return -1; // Out of memory physical frames capacity bounds
    }

    // ========================================================================
    // ADDRESS TRANSLATION ENGINE & VALID PAGE FAULT HANDLER
    // ========================================================================
    int getRealAddress(int virtualAddress) {
        int pageNumber = virtualAddress / pageSize;
        int offset = virtualAddress % pageSize;

        // Boundary checks
        if (pageNumber >= 40) {
            fout << "[OS RUNTIME ERROR]: Segmentation Fault! Virtual Page out of bounds." << endl;
            return -1;
        }

        // --- VALID PAGE FAULT DETECTED ---
        // If entry in Page Table is -1, it denotes unmapped logical memory page.
        if (pageTable[pageNumber] == -1) {
            cout << "OS KERNEL LOG: [PAGE FAULT ENCOUNTERED] - Page " << pageNumber << " is not mapped!" << endl;
            fout << "[OS KERNEL LOG]: Page Fault at Page " << pageNumber << ". Invoking Page Fault Handler..." << endl;

            // Resolve the Page Fault dynamically by mapping an empty frame
            int freeFrame = allocateFreeFrame();
            if (freeFrame == -1) {
                fout << "[OS CRITICAL HARDWARE EXCEPTION]: Out of physical memory allocations!" << endl;
                return -1;
            }

            pageTable[pageNumber] = freeFrame; // Update page table layout entry map
            cout << "OS KERNEL LOG: [PAGE FAULT HANDLED] - Allocated Frame " << freeFrame << " to Page " << pageNumber << endl;
            fout << "[OS KERNEL LOG]: Handled Page Fault. Mapped Page " << pageNumber << " -> Physical Frame " << freeFrame << endl;
        }

        // Return real translated physical address
        int frameNumber = pageTable[pageNumber];
        return (frameNumber * pageSize) + offset;
    }

    // Master Operating System Interrupt Loops
    void MOS() {
        int logicalAddr = ((IR[2] - '0') * 10) + (IR[3] - '0');
        int realAddr = getRealAddress(logicalAddr);

        if (realAddr == -1) return;

        if (SI == 1) { // READ Operation: read a card from fin into realAddr
            string line;
            if (getline(fin, line)) {
                for(size_t i = 0; i < line.length() && i < 40; i++) {
                    M[realAddr + (i / 4)][i % 4] = line[i];
                }
            }
        } 
        else if (SI == 2) { // WRITE Operation: write realAddr memory block to output log
            for(int i = 0; i < 10; i++) {
                for(int j = 0; j < 4; j++) {
                    fout << M[realAddr + i][j];
                }
            }
            fout << endl;
        } 
        else if (SI == 3) { // TERMINATE Operation: Conclude job cleanly
            fout << "\n------------------- JOB EXECUTED CLEANLY -------------------\n\n";
        }
        SI = 0;
    }

    // Instruction Decode-Execute cycle loop
    void ExecuteUserProgram() {
        while (true) {
            int currentRealIC = getRealAddress(IC);
            if (currentRealIC == -1) break;

            // Fetch instruction
            for(int i = 0; i < 4; i++) {
                IR[i] = M[currentRealIC][i];
            }
            IC++;

            string opcode = "";
            opcode += IR[0];
            opcode += IR[1];

            int logicalAddr = 0;
            if (IR[0] != 'H') {
                logicalAddr = ((IR[2] - '0') * 10) + (IR[3] - '0');
            }
            int realAddr = getRealAddress(logicalAddr);

            // Execute opcode commands
            if (opcode == "GD") { // Get Data
                SI = 1; MOS();
            } 
            else if (opcode == "PD") { // Print Data
                SI = 2; MOS();
            } 
            else if (opcode == "LR") { // Load Register
                for(int i = 0; i < 4; i++) R[i] = M[realAddr][i];
            } 
            else if (opcode == "SR") { // Store Register
                for(int i = 0; i < 4; i++) M[realAddr][i] = R[i];
            } 
            else if (opcode == "CR") { // Compare Register
                C = true;
                for(int i = 0; i < 4; i++) {
                    if (R[i] != M[realAddr][i]) C = false;
                }
            } 
            else if (opcode == "BT") { // Branch if True Condition
                if (C) IC = logicalAddr;
            } 
            else if (opcode == "AD") { // Simulated ADD command: R = R + M[realAddr]
                string r_str = "", m_str = "";
                for(int j=0; j<4; j++) {
                    if (R[j] != ' ') r_str += R[j];
                    if (M[realAddr][j] != ' ') m_str += M[realAddr][j];
                }
                int r_val = atoi(r_str.c_str());
                int m_val = atoi(m_str.c_str());
                char temp[16];
                snprintf(temp, sizeof(temp), "%04d", r_val + m_val);
                memcpy(R, temp, 4);
            }
            else if (IR[0] == 'H') { // Halt Execution
                SI = 3; MOS(); break;
            }
        }
    }

    // Batch OS card reader loader
    void Load() {
        string line;
        int virtualLoadingPointer = 0;

        while (getline(fin, line)) {
            if (line.empty()) continue;

            if (line.substr(0, 4) == "$AMJ") {
                init();
                virtualLoadingPointer = 0;
            } 
            else if (line.substr(0, 4) == "$DTA") {
                ExecuteUserProgram();
            } 
            else if (line.substr(0, 4) == "$END") {
                continue;
            } 
            else {
                // Read and load instruction card block into paged virtual memory
                for(size_t i = 0; i < line.length(); i += 4) {
                    int realTargetWordLocation = getRealAddress(virtualLoadingPointer);
                    
                    for(int j = 0; j < 4; j++) {
                        if ((i + j) < line.length()) {
                            M[realTargetWordLocation][j] = line[i + j];
                        } else {
                            M[realTargetWordLocation][j] = ' ';
                        }
                    }
                    virtualLoadingPointer++;
                }
            }
        }
    }
};

int main() {
    OS dynamicOS;
    dynamicOS.Load();
    return 0;
}
