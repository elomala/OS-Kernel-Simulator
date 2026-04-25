#pragma once

struct Frame {
    int frameID;
    bool isOccupied;
    int processID;
    int pageNumber;

    Frame(int id) : frameID(id), isOccupied(false), processID(-1), pageNumber(-1) {}
};