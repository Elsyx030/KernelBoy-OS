#pragma once

class CpuMonitor {
private:
    unsigned long long previousTotal = 0;
    unsigned long long previousIdle = 0;
    bool initialized = false;

public:
    double sample();
};
