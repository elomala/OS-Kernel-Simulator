#pragma once
#include "IScheduler.h"
#include <queue>

class FIFO : public IScheduler {
private:
    std::queue<std::shared_ptr<PCB>> readyQueue;

public:
    void addProcess(std::shared_ptr<PCB> pcb) override;
    std::shared_ptr<PCB> getNextProcess() override;

    // Non-preemptive, so requeue does nothing
    void requeueProcess(std::shared_ptr<PCB> pcb) override;

    bool isEmpty() override;
    int getQuantum() const override;
};