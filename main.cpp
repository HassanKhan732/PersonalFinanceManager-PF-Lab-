#include "common.h"
#include "user_management.h"

// Shows the welcome screen and lets users register, log in, or exit.
int main() {
    bool running = true;

    while (running) {
        clearScreen();
        std::cout << "============================================\n";
        std::cout << "  SMART PERSONAL FINANCE MANAGEMENT SYSTEM\n";
        std::cout << "============================================\n\n";
        std::cout << "1. Register\n";
        std::cout << "2. Login\n";
        std::cout << "3. Exit\n";

        int choice = readInteger("Choose an option: ");
        if (std::cin.eof()) {
            break;
        }

        switch (choice) {
            case 1:
                registerUser();
                if (!std::cin.eof()) {
                    pause();
                }
                break;
            case 2:
                if (loginUser() && !std::cin.eof()) {
                    pause();
                    if (!std::cin.eof()) {
                        showMainMenu();
                    }
                } else if (!std::cin.eof()) {
                    pause();
                }
                break;
            case 3:
                running = false;
                std::cout << "\nThank you for using the system. Goodbye!\n";
                break;
            default:
                std::cout << "\nPlease choose 1, 2, or 3.\n";
                if (!std::cin.eof()) {
                    pause();
                }
                break;
        }
    }

    currentUser.clear();
    return 0;
}
