#pragma once

class IPagePolicy {
public:
    virtual ~IPagePolicy() = default;

    // Called when a page is newly loaded into a physical frame
    virtual void pageLoaded(int frameIndex) = 0;

    // Called when an already-loaded page is accessed (Memory Hit)
    virtual void pageAccessed(int frameIndex) = 0;

    // Called when RAM is full and we need to choose who gets kicked out
    virtual int getVictimFrame() = 0;
};