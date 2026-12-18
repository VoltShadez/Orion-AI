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

// gives back a copy of the text with the spaces taken off the start and end
std::string Trim(const std::string& text);

// checks if the text has at least one letter in it
bool HasLetter(const std::string& text);

// asks for a name until it has a letter in it, and gives back Friend if nothing was typed
std::string AskName();

// gives back the current date and time, like 2026-12-12 09:30
std::string GetNow();
