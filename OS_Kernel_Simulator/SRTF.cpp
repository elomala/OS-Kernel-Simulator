#include "SRTF.h"

void SRTF::addProcess(std::shared_ptr<PCB> pcb) {
    readyQueue.push(pcb);
}

std::shared_ptr<PCB> SRTF::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    auto pcb = readyQueue.top();
    readyQueue.pop(); // Remove it while it runs
    return pcb;
}

void SRTF::requeueProcess(std::shared_ptr<PCB> pcb) {
    // If it gets preempted, push it back into the queue so it gets re-sorted
    readyQueue.push(pcb);
}

bool SRTF::isEmpty() {
    return readyQueue.empty();
}

int SRTF::getQuantum() const {
    return 1; // A quantum of 1 makes the Kernel stop and check the queue every millisecond
}