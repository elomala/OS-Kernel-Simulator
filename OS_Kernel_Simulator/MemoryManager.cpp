#include "MemoryManager.h"
#include <iostream>

MemoryManager::MemoryManager(int numFrames, std::shared_ptr<IPagePolicy> policy)
    : totalFrames(numFrames), replacementPolicy(policy), pageFaults(0), memoryHits(0) {
    for (int i = 0; i < numFrames; ++i) {
        physicalMemory.push_back(Frame(i));
    }
}

void MemoryManager::addProcess(std::shared_ptr<PCB> pcb) {
    processMap[pcb->processID] = pcb;
}

bool MemoryManager::accessPage(std::shared_ptr<PCB> pcb, int pageNumber) {
    // 1. Memory Hit
    if (pcb->pageTable.find(pageNumber) != pcb->pageTable.end()) {
        int frameIndex = pcb->pageTable[pageNumber];
        std::cout << "    [MMU Hit] Process " << pcb->processID << " accessed Page " << pageNumber << " in Frame " << frameIndex << ".\n";

        replacementPolicy->pageAccessed(frameIndex); // <-- Let LRU know it was used!
        memoryHits++;
        return true;
    }

    // 2. Memory Miss (Page Fault)
    pageFaults++;
    std::cout << "    [PAGE FAULT] Process " << pcb->processID << " requested Page " << pageNumber << ".\n";

    // 3. Find a free frame
    int targetFrame = -1;
    for (int i = 0; i < totalFrames; ++i) {
        if (!physicalMemory[i].isOccupied) {
            targetFrame = i;
            break;
        }
    }

    // 4. Memory is Full -> Execute Replacement Policy
    if (targetFrame == -1) {
        targetFrame = replacementPolicy->getVictimFrame();
        Frame& oldFrame = physicalMemory[targetFrame];

        std::cout << "    [EVICTION] RAM Full! Evicting Process " << oldFrame.processID << " Page " << oldFrame.pageNumber << " from Frame " << targetFrame << ".\n";

        // IMPORTANT: Remove the mapping from the evicted process's page table
        if (processMap.find(oldFrame.processID) != processMap.end()) {
            processMap[oldFrame.processID]->pageTable.erase(oldFrame.pageNumber);
        }
    }

    // 5. Load the new page into the target frame
    physicalMemory[targetFrame].isOccupied = true;
    physicalMemory[targetFrame].processID = pcb->processID;
    physicalMemory[targetFrame].pageNumber = pageNumber;

    // 6. Update current process's page table
    pcb->pageTable[pageNumber] = targetFrame;

    // 7. Tell the policy a new page was loaded
    replacementPolicy->pageLoaded(targetFrame);

    std::cout << "    [MMU Load] Loaded Page " << pageNumber << " into Frame " << targetFrame << ".\n";

    return false;
}

void MemoryManager::printStats() const {
    std::cout << "\n========== MMU STATISTICS ==========\n";
    std::cout << "Total Memory Hits: " << memoryHits << "\n";
    std::cout << "Total Page Faults: " << pageFaults << "\n";
    std::cout << "====================================\n\n";
}