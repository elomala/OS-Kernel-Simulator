#include "RoundRobin.h"

RoundRobin::RoundRobin(int quantum) : timeQuantum(quantum) {}

void RoundRobin::addProcess(std::shared_ptr<PCB> pcb) {
    readyQueue.push(pcb);
}

std::shared_ptr<PCB> RoundRobin::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    auto pcb = readyQueue.front();
    readyQueue.pop(); // Remove it from queue while it executes
    return pcb;
}

void RoundRobin::requeueProcess(std::shared_ptr<PCB> pcb) {
    if (pcb->remainingTime > 0) {
        readyQueue.push(pcb); // Preempted! Push to the back of the line
    }
}

bool RoundRobin::isEmpty() { return readyQueue.empty(); }
int RoundRobin::getQuantum() const { return timeQuantum; }