#include "LRUPolicy.h"

void LRUPolicy::pageLoaded(int frameIndex) {
    lruList.push_front(frameIndex);
    frameMap[frameIndex] = lruList.begin();
}

void LRUPolicy::pageAccessed(int frameIndex) {
    // Move the accessed frame to the front of the list
    if (frameMap.find(frameIndex) != frameMap.end()) {
        lruList.erase(frameMap[frameIndex]);
        lruList.push_front(frameIndex);
        frameMap[frameIndex] = lruList.begin();
    }
}

int LRUPolicy::getVictimFrame() {
    if (lruList.empty()) return 0;

    int victim = lruList.back(); // The least recently used is at the back
    lruList.pop_back();
    frameMap.erase(victim);

    return victim;
}