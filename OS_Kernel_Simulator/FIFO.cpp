#include "FIFO.h"

void FIFO::addProcess(std::shared_ptr<PCB> pcb) {
    readyQueue.push(pcb); // Push to the back of the line
}

std::shared_ptr<PCB> FIFO::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    auto pcb = readyQueue.front(); // Get the oldest one in line
    readyQueue.pop();              // Remove it from the queue
    return pcb;
}

void FIFO::requeueProcess(std::shared_ptr<PCB> pcb) {
    // FIFO is non-preemptive. Once a process starts, it doesn't get requeued.
}

bool FIFO::isEmpty() {
    return readyQueue.empty();
}

int FIFO::getQuantum() const {
    return 0; // 0 means non-preemptive to our Kernel
}