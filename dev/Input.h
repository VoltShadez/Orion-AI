#pragma once
#include <string>

// keeps asking until the user types a whole number between min and max
int GetNumber(int min, int max);

// keeps asking until the user types yes or no, and gives back true for yes
bool GetYesNo();

// gives back a lowercase copy of the text
std::string ToLower(const std::string& text);
