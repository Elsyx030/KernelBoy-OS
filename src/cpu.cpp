#include "cpu.hpp"

#include <fstream>
#include <string>

double CpuMonitor::sample() {
    std::ifstream file("/proc/stat");

    std::string label;

    unsigned long long user = 0;
    unsigned long long nice = 0;
    unsigned long long system = 0;
    unsigned long long idle = 0;
    unsigned long long iowait = 0;
    unsigned long long irq = 0;
    unsigned long long softirq = 0;
    unsigned long long steal = 0;

    if (!(file >> label >> user >> nice
               >> system >> idle >> iowait
               >> irq >> softirq >> steal)) {
        return -1.0;
    }

    if (label != "cpu") {
        return -1.0;
    }

    auto idleTime = idle + iowait;

    auto total = user + nice + system
               + idle + iowait + irq
               + softirq + steal;

    if (!initialized ||
        total < previousTotal ||
        idleTime < previousIdle) {

        previousTotal = total;
        previousIdle = idleTime;
        initialized = true;

        return -1.0;
    }

    auto totalDelta = total - previousTotal;
    auto idleDelta = idleTime - previousIdle;

    previousTotal = total;
    previousIdle = idleTime;

    if (totalDelta == 0 || idleDelta > totalDelta) {
        return -1.0;
    }

    return 100.0 *
        static_cast<double>(totalDelta - idleDelta)
        / static_cast<double>(totalDelta);
}
