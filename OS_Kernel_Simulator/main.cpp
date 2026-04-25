#include "Kernel.h"
#include "PCB.h"
#include "RoundRobin.h"
#include "SJF.h"
#include "Priority.h"
#include "FIFO.h"
#include "SRTF.h"
#include "MemoryManager.h"
#include "LRUPolicy.h"
#include "FIFOPolicy.h"
#include <memory>
#include <iostream>
#include <vector>
#include <limits> 
#include <string>

// --- NEW: Robust Input Validation Helper ---
int getValidatedInput(const std::string& prompt, int minVal, int maxVal = std::numeric_limits<int>::max()) {
    int value;
    while (true) {
        std::cout << prompt;
        // Check if input is an integer AND within our allowed range
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            // Clear the buffer in case they typed something like "4 abc"
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        else {
            // If they typed a letter or an out-of-bounds number
            if (maxVal == std::numeric_limits<int>::max()) {
                std::cout << "  [!] Invalid input. Please enter an integer greater than or equal to " << minVal << ".\n";
            }
            else {
                std::cout << "  [!] Invalid input. Please enter an integer between " << minVal << " and " << maxVal << ".\n";
            }
            // Clear the error state flags
            std::cin.clear();
            // Discard the bad input completely
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

int main() {
    std::cout << "===================================================\n";
    std::cout << "       MINI OS KERNEL SIMULATOR CONFIGURATION      \n";
    std::cout << "===================================================\n\n";

    // 1. RAM Capacity Configuration (Minimum 2 frames)
    int ramCapacity = getValidatedInput("Enter the capacity of RAM (Minimum 2 frames): ", 2);

    // 2. Paging Algorithm Selection (Only 1 or 2 allowed)
    std::cout << "\nSelect Page Replacement Algorithm:\n";
    std::cout << "1. FIFO (First-In-First-Out)\n";
    std::cout << "2. LRU (Least Recently Used)\n";
    int pagingChoice = getValidatedInput("Choice (1-2): ", 1, 2);

    std::shared_ptr<IPagePolicy> myPolicy;
    if (pagingChoice == 1) {
        myPolicy = std::make_shared<FIFOPolicy>();
    }
    else {
        myPolicy = std::make_shared<LRUPolicy>();
    }

    auto myMMU = std::make_shared<MemoryManager>(ramCapacity, myPolicy);

    // 3. Scheduling Algorithm Selection (Only 1 through 5 allowed)
    std::cout << "\nSelect CPU Scheduling Algorithm:\n";
    std::cout << "1. Round Robin\n";
    std::cout << "2. Shortest Job First (SJF)\n";
    std::cout << "3. Priority\n";
    std::cout << "4. FIFO (First-In-First-Out)\n";
    std::cout << "5. SRTF (Shortest Remaining Time First)\n";
    int schedChoice = getValidatedInput("Choice (1-5): ", 1, 5);

    std::shared_ptr<IScheduler> myScheduler;
    if (schedChoice == 1) {
        // Quantum must be at least 1
        int quantum = getValidatedInput(" -> Enter Time Quantum for Round Robin (Minimum 1): ", 1);
        myScheduler = std::make_shared<RoundRobin>(quantum);
    }
    else if (schedChoice == 2) {
        myScheduler = std::make_shared<SJF>();
    }
    else if (schedChoice == 3) {
        myScheduler = std::make_shared<Priority>();
    }
    else if (schedChoice == 4) {
        myScheduler = std::make_shared<FIFO>();
    }
    else if (schedChoice == 5) {
        myScheduler = std::make_shared<SRTF>();
    }

    // 4. Process Configuration (Minimum 2 processes)
    std::cout << "\n--- Process Specifications ---\n";
    int numProcesses = getValidatedInput("Enter the number of processes to simulate (Minimum 2): ", 2);

    Kernel myOS;
    myOS.setScheduler(myScheduler);
    myOS.setMemoryManager(myMMU);

    std::cout << "\n";
    for (int i = 1; i <= numProcesses; ++i) {
        std::cout << "[ Process " << i << " ]\n";
        // Arrival time can be 0, burst time must be at least 1, priority must be at least 1
        int arrival = getValidatedInput("  -> Arrival Time (>= 0): ", 0);
        int burst = getValidatedInput("  -> Burst Time   (>= 1): ", 1);
        int priority = getValidatedInput("  -> Priority     (>= 1): ", 1);

        myOS.addProcess(std::make_shared<PCB>(i, arrival, burst, priority));
        std::cout << "\n";
    }

    std::cout << "Configuration complete. Booting Kernel...\n\n";

    // Start Simulation & Print Output
    myOS.startOS();
    myMMU->printStats();

    return 0;
}