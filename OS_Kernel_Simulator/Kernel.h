#pragma once
#include <vector>
#include <memory>
#include <semaphore>
#include "PCB.h"
#include "IScheduler.h"
#include "MemoryManager.h" // <-- NEW: We need the MMU definition

class Kernel {
private:
    std::shared_ptr<IScheduler> scheduler;
    std::vector<std::shared_ptr<PCB>> allProcesses;
    std::shared_ptr<MemoryManager> mmu;
    std::binary_semaphore osSemaphore{0}; 
    int currentTime = 0;
    
    std::vector<int> timeline;
    // The actual code that runs inside every std::thread
    static void processWorker(std::shared_ptr<PCB> pcb, std::shared_ptr<TCB> tcb, Kernel* os);

public:
    Kernel() = default;
    ~Kernel() = default;

    void setScheduler(std::shared_ptr<IScheduler> sched);
    void setMemoryManager(std::shared_ptr<MemoryManager> memManager); // <-- NEW: Setter so main.cpp can plug in the RAM

    void addProcess(std::shared_ptr<PCB> pcb);
    void startOS();
    void wakeOS();
};