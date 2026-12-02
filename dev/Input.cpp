#include <iostream>
#include <stdexcept>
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
