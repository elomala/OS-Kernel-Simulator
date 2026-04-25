#pragma once
#include "IPagePolicy.h"
#include <list>
#include <unordered_map>

class LRUPolicy : public IPagePolicy {
private:
    // A list tracks the order (front = most recent, back = oldest)
    std::list<int> lruList;

    // Map provides O(1) lookup to find a frame inside the list quickly
    std::unordered_map<int, std::list<int>::iterator> frameMap;

public:
    void pageLoaded(int frameIndex) override;
    void pageAccessed(int frameIndex) override;
    int getVictimFrame() override;
};