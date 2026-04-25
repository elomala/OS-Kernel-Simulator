#include "Priority.h"

void Priority::addProcess(std::shared_ptr<PCB> pcb) { readyQueue.push(pcb); }

std::shared_ptr<PCB> Priority::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    auto pcb = readyQueue.top();
    readyQueue.pop();
    return pcb;
}

void Priority::requeueProcess(std::shared_ptr<PCB> pcb) {
    // Non-preemptive; this does nothing in Priority
}

bool Priority::isEmpty() { return readyQueue.empty(); }