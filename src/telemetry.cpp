#include "telemetry.hpp"

#include <fstream>
#include <sstream>
#include <string>
#include <sys/utsname.h>
#include <sys/statvfs.h>

SystemStats readSystemStats() {
    SystemStats stats;

    // Kernel information
    struct utsname info {};

    if (uname(&info) == 0) {
        stats.hostname = info.nodename;
        stats.architecture = info.machine;
        stats.kernel = info.release;
    }

    // CPU temperature
    std::ifstream tempFile(
        "/sys/class/thermal/thermal_zone0/temp"
    );

    double rawTemp = 0;

    if (tempFile >> rawTemp) {
        stats.temperature = rawTemp / 1000.0;
    }

    // System uptime
    std::ifstream uptimeFile("/proc/uptime");
    double seconds = 0;

    if (uptimeFile >> seconds) {
        stats.uptimeMinutes = seconds / 60.0;
    }

    // Memory information
    std::ifstream memFile("/proc/meminfo");

    std::string line;
    long total = 0;
    long available = 0;
    bool hasAvailable = false;

    while (std::getline(memFile, line)) {
        std::istringstream stream(line);
        std::string key;
        long value = 0;

        if (!(stream >> key >> value)) {
            continue;
        }

        if (key == "MemTotal:") {
            total = value;
        }

        if (key == "MemAvailable:") {
            available = value;
            hasAvailable = true;
        }
    }

    stats.memoryTotalMB = total / 1024;

    if (hasAvailable && total >= available) {
        stats.memoryUsedMB = (total - available) / 1024;
    }

    // Root filesystem
    struct statvfs disk {};

    if (statvfs("/", &disk) == 0) {
        constexpr double GiB =
            1024.0 * 1024.0 * 1024.0;

        stats.storageTotalGB =
            static_cast<double>(disk.f_blocks)
            * disk.f_frsize / GiB;

        stats.storageFreeGB =
            static_cast<double>(disk.f_bavail)
            * disk.f_frsize / GiB;
    }

    return stats;
}
