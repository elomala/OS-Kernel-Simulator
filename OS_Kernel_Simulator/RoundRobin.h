#pragma once
#include "IScheduler.h"
#include <queue>

class RoundRobin : public IScheduler {
private:
    std::queue<std::shared_ptr<PCB>> readyQueue;
    int timeQuantum;

public:
    RoundRobin(int quantum);
    void addProcess(std::shared_ptr<PCB> pcb) override;
    std::shared_ptr<PCB> getNextProcess() override;
    void requeueProcess(std::shared_ptr<PCB> pcb) override;
    bool isEmpty() override;
    int getQuantum() const override;
};