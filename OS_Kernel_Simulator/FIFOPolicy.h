#pragma once
#include "IPagePolicy.h"
#include <queue>

class FIFOPolicy : public IPagePolicy {
private:
    std::queue<int> fifoQueue;

public:
    void pageLoaded(int frameIndex) override;
    void pageAccessed(int frameIndex) override;
    int getVictimFrame() override;
};