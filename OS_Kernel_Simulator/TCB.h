#pragma once
#include <thread>
#include <semaphore>

// The Thread Control Block represents the actual execution context
class TCB {
public:
    enum class State { NEW, READY, RUNNING, BLOCKED, TERMINATED };

    int threadID;
    State currentState;

    // C++20 Semaphore used to pause and resume this specific thread
    std::binary_semaphore syncSemaphore{ 0 };

    // The actual hardware thread
    std::thread executionThread;

    TCB(int id);
    ~TCB();
};