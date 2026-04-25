#pragma once
#include <vector>
#include <memory>
#include "PCB.h"

class MetricsCollector {
public:
    // Takes the final list of processes and prints the formatted performance table
    static void printMetricsTable(const std::vector<std::shared_ptr<PCB>>& processes);

    // Takes a tick-by-tick timeline of which process was running and draws a Gantt chart
    static void printGanttChart(const std::vector<int>& timeline);
};