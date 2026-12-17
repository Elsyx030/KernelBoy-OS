#pragma once

#include <string>

struct SystemStats {
    std::string hostname = "unknown";
    std::string architecture = "unknown";
    std::string kernel = "unknown";

    double temperature = -1.0;
    double cpuUsage = -1.0;
    double uptimeMinutes = 0.0;

    long memoryTotalMB = 0;
    long memoryUsedMB = 0;

    double storageTotalGB = 0.0;
    double storageFreeGB = 0.0;
};

SystemStats readSystemStats();
