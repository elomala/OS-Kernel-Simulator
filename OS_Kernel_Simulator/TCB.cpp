#include "TCB.h"

TCB::TCB(int id) : threadID(id), currentState(State::NEW) {
    // Semaphore starts at 0, meaning the thread will block immediately when it tries to acquire it
}

TCB::~TCB() {
    if (executionThread.joinable()) {
        executionThread.join();
    }
}