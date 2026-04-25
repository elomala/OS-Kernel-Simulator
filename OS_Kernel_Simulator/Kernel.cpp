#include "Kernel.h"
#include "MetricsCollector.h"
#include <iostream>
#include <chrono>
#include <cstdlib> 

void Kernel::processWorker(std::shared_ptr<PCB> pcb, std::shared_ptr<TCB> tcb, Kernel* os) {
    while (true) {
        tcb->syncSemaphore.acquire();
        if (tcb->currentState == TCB::State::TERMINATED) break;

        if (os->mmu) {
            int pageToAccess = rand() % 5;
            os->mmu->accessPage(pcb, pageToAccess);
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        pcb->remainingTime--;

        os->wakeOS();
    }
}

void Kernel::wakeOS() { osSemaphore.release(); }
void Kernel::setScheduler(std::shared_ptr<IScheduler> sched) { scheduler = sched; }
void Kernel::setMemoryManager(std::shared_ptr<MemoryManager> memManager) { mmu = memManager; }

void Kernel::addProcess(std::shared_ptr<PCB> pcb) {
    allProcesses.push_back(pcb);


    if (mmu) mmu->addProcess(pcb);

    auto tcb = pcb->threads[0];
    tcb->executionThread = std::thread(processWorker, pcb, tcb, this);
}

void Kernel::startOS() {
    std::cout << "========== OS KERNEL BOOTING ==========\n";

    // Create a pool of jobs that haven't arrived yet
    std::vector<std::shared_ptr<PCB>> unarrived = allProcesses;

    // The OS runs as long as there are jobs waiting to arrive OR jobs in the ready queue
    while (!scheduler->isEmpty() || !unarrived.empty()) {

        // 1. Check if any new processes have arrived at the current time
        for (auto it = unarrived.begin(); it != unarrived.end(); ) {
            if ((*it)->arrivalTime <= currentTime) {
                scheduler->addProcess(*it);
                it = unarrived.erase(it);
            }
            else {
                ++it;
            }
        }

        // 2. If nobody is ready to run, the CPU idles
        if (scheduler->isEmpty()) {
            std::cout << "[Time " << currentTime << "] CPU is IDLE...\n";
            timeline.push_back(-1); // -1 represents an IDLE tick
            currentTime++;
            continue;
        }

        // 3. Normal Execution
        auto currentProcess = scheduler->getNextProcess();
        auto currentTCB = currentProcess->threads[0];

        int quantum = scheduler->getQuantum();
        int ticksRun = 0;

        currentTCB->currentState = TCB::State::RUNNING;

        while (currentProcess->remainingTime > 0) {
            std::cout << "[Time " << currentTime << "] CPU running Process " << currentProcess->processID << "\n";

            currentTCB->syncSemaphore.release();
            osSemaphore.acquire();

            timeline.push_back(currentProcess->processID);
            currentTime++;
            ticksRun++;

            // 4. CRITICAL: Check for arrivals during execution (Crucial for SRTF preemption)
            for (auto it = unarrived.begin(); it != unarrived.end(); ) {
                if ((*it)->arrivalTime <= currentTime) {
                    scheduler->addProcess(*it);
                    it = unarrived.erase(it);
                }
                else {
                    ++it;
                }
            }

            // 5. Context Switch Check
            if (quantum > 0 && ticksRun >= quantum && currentProcess->remainingTime > 0) {
                std::cout << "    -> Context Switch: Process " << currentProcess->processID << " preempted.\n";
                currentTCB->currentState = TCB::State::READY;
                scheduler->requeueProcess(currentProcess);
                break;
            }
        }

        if (currentProcess->remainingTime == 0) {
            currentTCB->currentState = TCB::State::TERMINATED;
            currentProcess->completionTime = currentTime;
            std::cout << "[OS] Process " << currentProcess->processID << " terminated at time " << currentTime << ".\n\n";
            currentTCB->syncSemaphore.release();
        }
    }
    std::cout << "========== ALL PROCESSES FINISHED ==========\n";

    for (auto& p : allProcesses) {
        p->turnaroundTime = p->completionTime - p->arrivalTime;
        p->waitingTime = p->turnaroundTime - p->burstTime;
    }

    MetricsCollector::printGanttChart(timeline);
    MetricsCollector::printMetricsTable(allProcesses);
}