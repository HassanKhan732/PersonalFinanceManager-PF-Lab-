#include "user_management.h"

#include "income.h"
#include "expense.h"
#include "budget.h"
#include "reports.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

std::string currentUser;

namespace {

// Creates users.txt if it does not exist and reports file errors.
bool ensureUsersFile() {
    std::ifstream input("users.txt");
    if (input.is_open()) {
        return true;
    }

    std::ofstream output("users.txt", std::ios::app);
    if (!output.is_open()) {
        std::cout << "Error: Could not create or open users.txt.\n";
        return false;
    }
    return true;
}

// Reads a line of user input and reports whether input is still available.
bool readLine(const std::string& prompt, std::string& value) {
    std::cout << prompt;
    if (!std::getline(std::cin, value)) {
        return false;
    }
    return true;
}

// Checks the minimum length and file-format rules for a password.
bool validPassword(const std::string& password) {
    return password.length() >= 4 &&
           password.find('|') == std::string::npos;
}

// Checks that a profile name is not empty or made only of whitespace.
bool validFullName(const std::string& name) {
    return name.find_first_not_of(" \t\r\n") != std::string::npos &&
           name.find('|') == std::string::npos;
}

// Asks for a new password and saves it after checking the old password.
void changePassword() {
    User user;
    std::string oldPassword;
    std::string newPassword;

    if (!loadUser(currentUser, user)) {
        std::cout << "Error: Could not load your profile.\n";
        return;
    }

    if (!readLine("Enter your current password: ", oldPassword)) {
        return;
    }
    if (oldPassword != user.password) {
        std::cout << "The current password is incorrect.\n";
        return;
    }

    if (!readLine("Enter your new password (at least 4 characters): ",
                  newPassword)) {
        return;
    }
    if (!validPassword(newPassword)) {
        std::cout << "Password must be at least 4 characters and cannot "
                     "contain '|'.\n";
        return;
    }

    if (updatePassword(currentUser, newPassword)) {
        std::cout << "Password changed successfully.\n";
    } else {
        std::cout << "Error: Could not update your password.\n";
    }
}

} // namespace

// Reads a whole-number choice and recovers from invalid keyboard input.
int readInteger(const std::string& prompt) {
    int value;

    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        if (std::cin.eof()) {
            return -1;
        }

        std::cout << "Please enter a whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Clears the terminal using the command for the current operating system.
void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

// Waits for the user to press Enter.
void pause() {
    std::string line;
    std::cout << "\nPress Enter to continue...";
    std::getline(std::cin, line);
}

// Checks whether a username is already stored in users.txt.
bool userExists(const std::string& username) {
    std::ifstream input("users.txt");
    std::string line;

    while (std::getline(input, line)) {
        std::string::size_type first = line.find('|');
        std::string::size_type second = line.find('|', first + 1);
        if (first != std::string::npos && second != std::string::npos &&
            line.substr(0, first) == username) {
            return true;
        }
    }
    return false;
}

// Collects registration details and appends a new user to users.txt.
bool registerUser() {
    std::string username;
    std::string password;
    std::string fullName;

    std::cout << "\n--- User Registration ---\n";
    if (!ensureUsersFile()) {
        return false;
    }
    if (!readLine("Full name: ", fullName) ||
        !readLine("Username (at least 3 characters, no spaces): ", username) ||
        !readLine("Password (at least 4 characters): ", password)) {
        return false;
    }

    if (!validFullName(fullName)) {
        std::cout << "Please enter a full name without the '|' character.\n";
        return false;
    }
    if (username.length() < 3 ||
        username.find_first_of(" \t\r\n|") != std::string::npos) {
        std::cout << "Username must be at least 3 characters, contain no "
                     "spaces, and cannot contain '|'.\n";
        return false;
    }
    if (!validPassword(password)) {
        std::cout << "Password must be at least 4 characters and cannot "
                     "contain '|'.\n";
        return false;
    }
    if (userExists(username)) {
        std::cout << "That username is already registered.\n";
        return false;
    }

    // Plain-text passwords are used for this course project; this is not secure.
    std::ofstream output("users.txt", std::ios::app);
    if (!output.is_open()) {
        std::cout << "Error: Could not open users.txt for writing.\n";
        return false;
    }
    output << username << "|" << password << "|" << fullName << "\n";
    output.close();
    if (!output) {
        std::cout << "Error: Could not save the new user.\n";
        return false;
    }

    std::cout << "Registration successful. You can now log in.\n";
    return true;
}

// Checks credentials and allows at most three login attempts.
bool loginUser() {
    const int maximumAttempts = 3;
    std::string username;
    std::string password;
    User user;

    std::cout << "\n--- Login ---\n";
    if (!ensureUsersFile()) {
        return false;
    }
    for (int attempt = 1; attempt <= maximumAttempts; ++attempt) {
        if (!readLine("Username: ", username) ||
            !readLine("Password: ", password)) {
            return false;
        }

        if (loadUser(username, user) && user.password == password) {
            currentUser = username;
            std::cout << "\nWelcome, " << user.fullName << "!\n";
            return true;
        }

        std::cout << "Incorrect username or password. ";
        if (attempt < maximumAttempts) {
            std::cout << "Attempts remaining: "
                      << maximumAttempts - attempt << ".\n";
        } else {
            std::cout << "Returning to the start menu.\n";
        }
    }
    return false;
}

// Loads a user's details from users.txt.
bool loadUser(const std::string& username, User& out) {
    std::ifstream input("users.txt");
    std::string line;

    while (std::getline(input, line)) {
        std::string::size_type first = line.find('|');
        if (first == std::string::npos) {
            continue;
        }

        std::string::size_type second = line.find('|', first + 1);
        if (second == std::string::npos) {
            continue;
        }

        if (line.substr(0, first) == username) {
            out.username = line.substr(0, first);
            out.password = line.substr(first + 1, second - first - 1);
            out.fullName = line.substr(second + 1);
            return true;
        }
    }
    return false;
}

// Replaces a user's password in users.txt while retaining a backup on errors.
bool updatePassword(const std::string& username, const std::string& newPass) {
    if (!validPassword(newPass)) {
        return false;
    }

    std::ifstream input("users.txt");
    if (!input.is_open()) {
        return false;
    }

    std::vector<User> users;
    std::string line;
    bool foundUser = false;
    while (std::getline(input, line)) {
        std::string::size_type first = line.find('|');
        std::string::size_type second =
            first == std::string::npos ? std::string::npos
                                       : line.find('|', first + 1);
        if (first == std::string::npos || second == std::string::npos) {
            continue;
        }

        User user;
        user.username = line.substr(0, first);
        user.password = line.substr(first + 1, second - first - 1);
        user.fullName = line.substr(second + 1);
        if (user.username == username) {
            user.password = newPass;
            foundUser = true;
        }
        users.push_back(user);
    }
    input.close();

    if (!foundUser) {
        return false;
    }

    std::ofstream output("users.tmp", std::ios::trunc);
    if (!output.is_open()) {
        return false;
    }
    for (std::size_t i = 0; i < users.size(); ++i) {
        output << users[i].username << "|" << users[i].password << "|"
               << users[i].fullName << "\n";
    }
    output.close();
    if (!output) {
        std::remove("users.tmp");
        return false;
    }

    if (std::rename("users.txt", "users.bak") != 0) {
        std::remove("users.tmp");
        std::cout << "Error: Could not safely replace users.txt. "
                     "Check whether users.bak already exists.\n";
        return false;
    }
    if (std::rename("users.tmp", "users.txt") != 0) {
        std::rename("users.bak", "users.txt");
        std::remove("users.tmp");
        return false;
    }
    std::remove("users.bak");
    return true;
}

// Displays profile options for the signed-in user.
void showProfileMenu() {
    bool inProfileMenu = true;

    do {
        clearScreen();
        std::cout << "--- My Profile ---\n";
        std::cout << "1. View profile\n";
        std::cout << "2. Change password\n";
        std::cout << "3. Back\n";
        int choice = readInteger("Choose an option: ");
        if (std::cin.eof()) {
            return;
        }

        switch (choice) {
            case 1: {
                User user;
                if (loadUser(currentUser, user)) {
                    std::cout << "\nName: " << user.fullName << "\n";
                    std::cout << "Username: " << user.username << "\n";
                } else {
                    std::cout << "Error: Could not load your profile.\n";
                }
                pause();
                break;
            }
            case 2:
                changePassword();
                if (!std::cin.eof()) {
                    pause();
                }
                break;
            case 3:
                inProfileMenu = false;
                break;
            default:
                std::cout << "Please choose 1, 2, or 3.\n";
                pause();
                break;
        }

        if (std::cin.eof()) {
            return;
        }
    } while (inProfileMenu);
}

// Displays the main menu until the user logs out.
void showMainMenu() {
    bool loggedIn = true;

    do {
        clearScreen();
        std::cout << "--- Main Menu ---\n";
        std::cout << "1. Income Management\n";
        std::cout << "2. Expense Management\n";
        std::cout << "3. Budget and Savings\n";
        std::cout << "4. Financial Reports\n";
        std::cout << "5. My Profile\n";
        std::cout << "6. Logout\n";
        int choice = readInteger("Choose an option: ");
        if (std::cin.eof()) {
            break;
        }

        switch (choice) {
            case 1:
                incomeMenu();
                pause();
                break;
            case 2:
                expenseMenu();
                pause();
                break;
            case 3:
                budgetMenu();
                pause();
                break;
            case 4:
                reportMenu();
                pause();
                break;
            case 5:
                showProfileMenu();
                break;
            case 6:
                currentUser.clear();
                loggedIn = false;
                std::cout << "You have been logged out.\n";
                pause();
                break;
            default:
                std::cout << "Please choose a number from 1 to 6.\n";
                pause();
                break;
        }

        if (std::cin.eof()) {
            loggedIn = false;
        }
    } while (loggedIn);
}
