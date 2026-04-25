#pragma once
#include <vector>
#include <unordered_map>
#include <memory>
#include "TCB.h"

// The Process Control Block holds the metadata for the process
class PCB {
public:
    int processID;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int priority;

    // Metrics for evaluation
    int waitingTime;
    int turnaroundTime;
    int completionTime;

    // A process can have one or more threads
    std::vector<std::shared_ptr<TCB>> threads;

    // Page Table: Maps Virtual Page Number to Physical Frame Number
    std::unordered_map<int, int> pageTable;

    PCB(int id, int arrival, int burst, int prio);
};