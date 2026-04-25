#include "MetricsCollector.h"
#include <iostream>
#include <iomanip>

void MetricsCollector::printMetricsTable(const std::vector<std::shared_ptr<PCB>>& processes) {
    double totalWT = 0, totalTAT = 0;

    std::cout << "\n================================ PERFORMANCE METRICS ================================\n";
    std::cout << std::left << std::setw(10) << "Process"
        << std::setw(10) << "Arrival"
        << std::setw(10) << "Burst"
        << std::setw(15) << "Completion"
        << std::setw(10) << "Waiting"
        << std::setw(15) << "Turnaround" << "\n";
    std::cout << "-------------------------------------------------------------------------------------\n";

    for (const auto& p : processes) {
        totalWT += p->waitingTime;
        totalTAT += p->turnaroundTime;

        std::cout << "P" << std::left << std::setw(9) << p->processID
            << std::setw(10) << p->arrivalTime
            << std::setw(10) << p->burstTime
            << std::setw(15) << p->completionTime
            << std::setw(10) << p->waitingTime
            << std::setw(15) << p->turnaroundTime << "\n";
    }

    std::cout << "-------------------------------------------------------------------------------------\n";
    std::cout << "Average Waiting Time:    " << std::fixed << std::setprecision(2) << (totalWT / processes.size()) << "\n";
    std::cout << "Average Turnaround Time: " << std::fixed << std::setprecision(2) << (totalTAT / processes.size()) << "\n";
    std::cout << "=====================================================================================\n";
}

void MetricsCollector::printGanttChart(const std::vector<int>& timeline) {
    if (timeline.empty()) return;

    std::cout << "\n==================================== GANTT CHART ====================================\n";
    std::cout << "|";

    int currentProc = timeline[0];
    std::vector<int> timeMarks = { 0 };

    for (size_t i = 1; i <= timeline.size(); ++i) {
        if (i == timeline.size() || timeline[i] != currentProc) {
            // Check for the -1 IDLE marker
            if (currentProc == -1) {
                std::cout << " IDLE |";
            }
            else {
                std::cout << "  P" << currentProc << "  |";
            }

            timeMarks.push_back(static_cast<int>(i));
            if (i < timeline.size()) currentProc = timeline[i];
        }
    }
    std::cout << "\n";

    for (int t : timeMarks) {
        std::cout << std::left << std::setw(7) << t;
    }
    std::cout << "\n=====================================================================================\n";
}