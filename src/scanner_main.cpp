#include "scanner.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << "KernelBoy ROM Scanner v0.0.5\n";

    if (argc != 3) {
        std::cerr << "Usage: scanner ROM_DIR DATABASE\n";
        return 1;
    }

    return scanGames(argv[1], argv[2]) ? 0 : 1;
}
