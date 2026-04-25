#pragma once
#include "IScheduler.h"
#include <queue>
#include <vector>

// Comparator to sort processes by smallest REMAINING Time
struct SRTFCompare {
    bool operator()(const std::shared_ptr<PCB>& a, const std::shared_ptr<PCB>& b) {
        // If remaining times are tied, the one that arrived first wins
        if (a->remainingTime == b->remainingTime) {
            return a->arrivalTime > b->arrivalTime;
        }
        return a->remainingTime > b->remainingTime;
    }
};

class SRTF : public IScheduler {
private:
    std::priority_queue<std::shared_ptr<PCB>, std::vector<std::shared_ptr<PCB>>, SRTFCompare> readyQueue;

public:
    void addProcess(std::shared_ptr<PCB> pcb) override;
    std::shared_ptr<PCB> getNextProcess() override;
    void requeueProcess(std::shared_ptr<PCB> pcb) override; // SRTF is preemptive!
    bool isEmpty() override;

    // We return 1 to force the Kernel to re-evaluate the queue every single tick
    int getQuantum() const override;
};