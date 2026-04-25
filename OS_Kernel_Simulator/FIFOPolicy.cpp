#include "FIFOPolicy.h"

void FIFOPolicy::pageLoaded(int frameIndex) {
    fifoQueue.push(frameIndex); // Add to the back of the line
}

void FIFOPolicy::pageAccessed(int frameIndex) {
    // FIFO ignores subsequent accesses. Only the load time matters.
}

int FIFOPolicy::getVictimFrame() {
    if (fifoQueue.empty()) return 0;
    int victim = fifoQueue.front();
    fifoQueue.pop(); // Remove the oldest frame
    return victim;
}