#include "SJF.h"

void SJF::addProcess(std::shared_ptr<PCB> pcb) { readyQueue.push(pcb); }

std::shared_ptr<PCB> SJF::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    auto pcb = readyQueue.top();
    readyQueue.pop();
    return pcb;
}

void SJF::requeueProcess(std::shared_ptr<PCB> pcb) {
    // Non-preemptive; this does nothing in SJF
}

bool SJF::isEmpty() { return readyQueue.empty(); }