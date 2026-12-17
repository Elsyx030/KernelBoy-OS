#include "telemetry.hpp"

#include <iostream>
#include <iomanip>
#include <cassert>

int main() {
    SystemStats stats = readSystemStats();

    assert(stats.hostname != "unknown");
    assert(stats.architecture != "unknown");
    assert(stats.memoryTotalMB > 0);
    assert(stats.memoryUsedMB >= 0);
    assert(stats.memoryUsedMB <= stats.memoryTotalMB);
    assert(stats.storageTotalGB > 0);
    assert(stats.storageFreeGB >= 0);
    assert(stats.storageFreeGB <= stats.storageTotalGB);

    std::cout << std::fixed << std::setprecision(1);

    std::cout << "Hostname: "
              << stats.hostname << '\n';

    std::cout << "Architecture: "
              << stats.architecture << '\n';

    std::cout << "Kernel: "
              << stats.kernel << '\n';

    if (stats.temperature >= 0) {
        std::cout << "Temperature: "
                  << stats.temperature << " C\n";
    } else {
        std::cout << "Temperature: unavailable\n";
    }

    std::cout << "Memory: "
              << stats.memoryUsedMB << " / "
              << stats.memoryTotalMB << " MiB\n";

    std::cout << "Storage free: "
              << stats.storageFreeGB << " / "
              << stats.storageTotalGB << " GiB\n";

    std::cout << "Uptime: "
              << stats.uptimeMinutes << " min\n";

    std::cout << "All telemetry tests passed!\n";

    return 0;
}
