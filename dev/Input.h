#pragma once
#include <string>

// keeps asking until the user types a whole number between min and max
int GetNumber(int min, int max);

// keeps asking until the user types yes or no, and gives back true for yes
bool GetYesNo();

// gives back a lowercase copy of the text
std::string ToLower(const std::string& text);

// gives back a lowercase copy of the text with apostrophes taken out and long repeats cut to two letters, so "what's" matches "whats" and "gooo" matches "goo"
std::string Simplify(const std::string& text);
