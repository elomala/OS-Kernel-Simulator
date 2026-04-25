#pragma once
#include <vector>
#include <memory>
#include <unordered_map>
#include "Frame.h"
#include "PCB.h"
#include "IPagePolicy.h"

class MemoryManager {
private:
    std::vector<Frame> physicalMemory;
    int totalFrames;
    int pageFaults;
    int memoryHits;

    std::shared_ptr<IPagePolicy> replacementPolicy;

    // Keep track of processes so we can update their page tables upon eviction
    std::unordered_map<int, std::shared_ptr<PCB>> processMap;

public:
    MemoryManager(int numFrames, std::shared_ptr<IPagePolicy> policy);

    void addProcess(std::shared_ptr<PCB> pcb);
    bool accessPage(std::shared_ptr<PCB> pcb, int pageNumber);
    void printStats() const;
};