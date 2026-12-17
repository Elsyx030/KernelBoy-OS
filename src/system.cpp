
#include "system.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sys/utsname.h>

void showSystemInfo() {
    struct utsname info {};

    std::cout << "\n=== SYSTEM INFORMATION ===\n";

    if (uname(&info) == 0) {
        std::cout << "Hostname: " << info.nodename << '\n';
        std::cout << "Kernel: " << info.release << '\n';
        std::cout << "Architecture: " << info.machine << '\n';
    }

    std::ifstream temp(
        "/sys/class/thermal/thermal_zone0/temp"
    );

    double temperature;

    if (temp >> temperature) {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "CPU Temperature: "
                  << temperature / 1000.0 << " C\n";
    }

    std::ifstream uptime("/proc/uptime");
    double seconds;

    if (uptime >> seconds) {
        std::cout << "Uptime: "
                  << static_cast<long>(seconds / 60)
                  << " minutes\n";
    }

    std::cout << "==========================\n";
}
