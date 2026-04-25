#include "PCB.h"

PCB::PCB(int id, int arrival, int burst, int prio)
    : processID(id), arrivalTime(arrival), burstTime(burst), remainingTime(burst),
    priority(prio), waitingTime(0), turnaroundTime(0), completionTime(0) {

    // Every process starts with at least one main thread
    threads.push_back(std::make_shared<TCB>(id));
}