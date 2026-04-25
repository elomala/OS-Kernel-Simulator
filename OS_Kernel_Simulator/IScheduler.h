#pragma once
#include <memory>
#include "PCB.h"

// The abstract base class for all scheduling algorithms
class IScheduler {
public:
    virtual ~IScheduler() = default;

    virtual void addProcess(std::shared_ptr<PCB> pcb) = 0;

    // Returns the next process to execute and removes it from the ready queue
    virtual std::shared_ptr<PCB> getNextProcess() = 0;

    // Used by preemptive algorithms (like RR) to put a process back in line
    virtual void requeueProcess(std::shared_ptr<PCB> pcb) = 0;

    virtual bool isEmpty() = 0;

    // Returns 0 for non-preemptive algorithms, or >0 for the Time Quantum in RR
    virtual int getQuantum() const = 0;
};