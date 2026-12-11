#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <fstream>
#include <string>
#include <limits>

extern std::string currentUser;

// Reads a whole-number choice and recovers from invalid keyboard input.
int readInteger(const std::string& prompt);

// Clears the terminal using the command for the current operating system.
void clearScreen();

// Waits for the user to press Enter.
void pause();

#endif
