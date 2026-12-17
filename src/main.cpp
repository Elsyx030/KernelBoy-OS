
#include <iostream>

using namespace std;

void showMenu() {
    cout << "\n============================\n";
    cout << "       KERNELBOY OS\n";
    cout << "          v0.0.1\n";
    cout << "============================\n\n";

    cout << "[1] Play Games\n";
    cout << "[2] Game Library\n";
    cout << "[3] Settings\n";
    cout << "[4] System Information\n";
    cout << "[0] Exit\n\n";

    cout << "kernelboy > ";
}

int main() {
    char choice;
    bool running = true;

    while (running) {
        showMenu();

        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
            case '1':
                cout << "Starting Game Engine...\n";
                break;

            case '2':
                cout << "Opening Game Library...\n";
                break;

            case '3':
                cout << "Opening Settings...\n";
                break;

            case '4':
                cout << "KernelBoy OS v0.0.1\n";
                cout << "Architecture: ARMv6\n";
                break;

            case '0':
                cout << "Goodbye!\n";
                running = false;
                break;

            default:
                cout << "Invalid input!\n";
        }
    }

    return 0;
}
