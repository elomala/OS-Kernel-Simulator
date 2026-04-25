#pragma once
#include "IScheduler.h"
#include <queue>
#include <vector>

// Comparator to sort processes by smallest Burst Time
struct SJFCompare {
    bool operator()(const std::shared_ptr<PCB>& a, const std::shared_ptr<PCB>& b) {
        return a->burstTime > b->burstTime;
    }
};

class SJF : public IScheduler {
private:
    std::priority_queue<std::shared_ptr<PCB>, std::vector<std::shared_ptr<PCB>>, SJFCompare> readyQueue;

public:
    void addProcess(std::shared_ptr<PCB> pcb) override;
    std::shared_ptr<PCB> getNextProcess() override;
    void requeueProcess(std::shared_ptr<PCB> pcb) override;
    bool isEmpty() override;
    int getQuantum() const override { return 0; } // Non-preemptive
};