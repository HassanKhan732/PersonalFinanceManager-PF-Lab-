#ifndef USER_MANAGEMENT_H
#define USER_MANAGEMENT_H

#include "common.h"

struct User {
    std::string username;
    std::string password;
    std::string fullName;
};

// Checks whether a username is already stored in users.txt.
bool userExists(const std::string& username);

// Collects registration details and appends a new user to users.txt.
bool registerUser();

// Checks credentials and allows at most three login attempts.
bool loginUser();

// Loads a user's details from users.txt.
bool loadUser(const std::string& username, User& out);

// Replaces a user's password in users.txt.
bool updatePassword(const std::string& username, const std::string& newPass);

// Displays the main menu until the user logs out.
void showMainMenu();

// Displays profile options for the signed-in user.
void showProfileMenu();

#endif
