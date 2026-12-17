#include <iostream>
#include <stdexcept>
#include <cctype>
#include <ctime>
#include "Input.h"

// keeps asking until the user types a whole number between min and max
int GetNumber(int min, int max)
{
	// holds whatever the user types
	std::string input;

	// keep asking until we get a good number
	while (true)
	{
		// read the whole line the user typed, and stop asking if the input stream closed
		if (!std::getline(std::cin, input))
		{
			// send back the highest option so the program can close safely
			return max;
		}

		// try to turn the text into a number
		try
		{
			// holds how many characters stoi was able to use
			size_t used = 0;

			// convert the text into a whole number
			int choice = std::stoi(input, &used);

			// check if there was anything extra after the number
			if (used != input.size())
			{
				// treat extra characters the same as bad input
				throw std::invalid_argument("extra characters");
			}

			// check that the number is in the allowed range
			if (choice < min || choice > max)
			{
				// let the user know the number is out of range
				std::cout << "Please pick a number from " << min << " to " << max << ": ";
			}
			else
			{
				// the choice is good, so send it back
				return choice;
			}
		}
		// runs when the text isn't a number at all
		catch (const std::invalid_argument&)
		{
			// let the user know they need to type a number
			std::cout << "That's not a number. Try again: ";
		}
		// runs when the number is too big to fit in an int
		catch (const std::out_of_range&)
		{
			// let the user know the number is too big
			std::cout << "That number is too big. Try again: ";
		}
	}
}

// keeps asking until the user types yes or no, and gives back true for yes
bool GetYesNo()
{
	// holds whatever the user types
	std::string input;

	// keep asking until we get a yes or a no
	while (true)
	{
		// read the whole line the user typed, and stop asking if the input stream closed
		if (!std::getline(std::cin, input))
		{
			// send back no so nothing gets changed
			return false;
		}

		// make a lowercase copy of the answer
		std::string answer = ToLower(input);

		// check if the user said yes
		if (answer == "y" || answer == "yes")
		{
			// send back yes
			return true;
		}

		// check if the user said no
		if (answer == "n" || answer == "no")
		{
			// send back no
			return false;
		}

		// let the user know what they need to type
		std::cout << "Please type y for yes or n for no: ";
	}
}

// gives back a lowercase copy of the text
std::string ToLower(const std::string& text)
{
	// make a copy of the text so the original doesn't change
	std::string lower = text;

	// go through every letter in the copy
	for (char& letter : lower)
	{
		// change the letter to lowercase
		letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
	}

	// send back the lowercase copy
	return lower;
}

// gives back a lowercase copy of the text with apostrophes taken out and long repeats cut to two letters, so "what's" matches "whats" and "gooo" matches "goo"
std::string Simplify(const std::string& text)
{
	// make a lowercase copy of the text
	std::string lower = ToLower(text);

	// holds the text without apostrophes
	std::string simple;

	// go through every letter in the lowercase copy
	for (char letter : lower)
	{
		// check if the last two letters kept are the same as this one, like the extra o's in "gooo"
		bool repeated = simple.size() >= 2 && simple[simple.size() - 1] == letter && simple[simple.size() - 2] == letter;

		// check if the letter isn't an apostrophe and isn't a third repeat in a row
		if (letter != '\'' && !repeated)
		{
			// keep the letter
			simple += letter;
		}
	}

	// send back the simplified copy
	return simple;
}

// gives back a copy of the text with the spaces taken off the start and end
std::string Trim(const std::string& text)
{
	// find the first character that isn't a space or tab
	size_t start = text.find_first_not_of(" \t");

	// check if the text was nothing but spaces
	if (start == std::string::npos)
	{
		// send back an empty string
		return "";
	}

	// find the last character that isn't a space or tab
	size_t end = text.find_last_not_of(" \t");

	// send back just the part between them
	return text.substr(start, end - start + 1);
}

// checks if the text has at least one letter in it
bool HasLetter(const std::string& text)
{
	// go through every character in the text
	for (char letter : text)
	{
		// check if this character is a letter
		if (std::isalpha((unsigned char)letter))
		{
			// found a letter
			return true;
		}
	}

	// no letters were found
	return false;
}

// gives back the current date and time, like 2026-12-12 09:30
std::string GetNow()
{
	// get the current time
	std::time_t now = std::time(nullptr);

	// holds the time split into year, month, day, hour and minute
	std::tm parts{};

	// fill in the parts using the computer's local time
	localtime_s(&parts, &now);

	// holds the formatted date and time
	char text[20];

	// format the date and time, like 2026-12-12 09:30
	std::strftime(text, sizeof(text), "%Y-%m-%d %H:%M", &parts);

	// send the formatted date and time back
	return std::string(text);
}

// asks for a name and gives it back, or Friend if nothing was typed
std::string AskName()
{
	// holds the name the user types
	std::string name;

	// ask the user for their name
	std::cout << "What's your name? (press Enter to skip) ";

	// read the whole name, even if it has spaces, and check if the input closed
	if (!std::getline(std::cin, name))
	{
		// clear out the name so they get called Friend
		name.clear();
	}

	// take the spaces off the start and end of the name
	name = Trim(name);

	// keep asking while the name has something in it but no letters, like "123"
	while (!name.empty() && !HasLetter(name))
	{
		// let the user know a name needs a letter
		std::cout << "A name needs at least one letter. Try again, or press Enter to skip: ";

		// read the name again, and check if the input closed
		if (!std::getline(std::cin, name))
		{
			// clear out the name so they get called Friend
			name.clear();
		}

		// take the spaces off the start and end of the new name
		name = Trim(name);
	}

	// check if the user didn't type a name
	if (name.empty())
	{
		// call them friend instead
		name = "Friend";
	}

	// send the name back
	return name;
}
