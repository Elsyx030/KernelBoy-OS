#include "cpu.hpp"

#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>

int main() {
    CpuMonitor monitor;

    monitor.sample();

    for (int i = 0; i < 5; i++) {
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );

        double usage = monitor.sample();

        if (usage < 0 || usage > 100) {
            std::cerr << "Invalid CPU measurement\n";
            return 1;
        }

        std::cout << std::fixed
                  << std::setprecision(1)
                  << "CPU usage: "
                  << usage << "%\n";
    }

    std::cout << "CPU monitoring test passed!\n";

    return 0;
}
