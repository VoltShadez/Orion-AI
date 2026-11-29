#include <iostream>
#include <string>
#include <stdexcept>
#include "Brain.h"
#include "User.h"
#include "ChatBot.h"

// shows the main menu options
void ShowMenu()
{
	// print the menu title
	std::cout << "\n===== ORION MENU =====\n";

	// option to chat with Orion
	std::cout << "1. Chat with Orion\n";

	// option to teach Orion something new
	std::cout << "2. Teach Orion\n";

	// option to see everything Orion knows
	std::cout << "3. View what Orion knows\n";

	// option to see the user's profile
	std::cout << "4. View your profile\n";

	// option to see the chat history
	std::cout << "5. View chat history\n";

	// option to close the program
	std::cout << "6. Exit\n";

	// ask the user to pick an option
	std::cout << "Choose an option: ";
}

// keeps asking until the user types a whole number between min and max
int GetMenuChoice(int min, int max)
{
	// holds whatever the user types
	std::string input;

	// keep asking until we get a good number
	while (true)
	{
		// read the whole line the user typed, and stop asking if the input stream closed
		if (!std::getline(std::cin, input))
		{
			// send back the last option so the program can close safely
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

			// check that the number is one of the menu options
			if (choice < min || choice >= max)
			{
				// let the user know the number isn't on the menu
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

int main()
{
	// Orion's brain that holds everything it knows
	Brain brain;

	// the person talking to Orion
	User user;

	// teach Orion how to answer a greeting
	brain.AddResponse("hello", "Hey there! I'm Orion.");

	// teach Orion how to answer when asked how it's doing
	brain.AddResponse("how are you", "I'm doing great, thanks for asking!");

	// teach Orion how to say goodbye
	brain.AddResponse("See you later!", "bye");

	// print a starting message so we know the project runs
	std::cout << "Orion is starting up...\n";

	// holds the name the user types
	std::string name;

	// ask the user for their name
	std::cout << "What's your name? ";

	// read the whole name, even if it has spaces
	std::getline(std::cin, name);

	// use a default name if the user didn't type one
	if (name.empty())
	{
		// call them friend instead
		name = "Friend";
	}

	// save the name in the user
	user.SetName(name);

	// make the ChatBot and give it the addresses of the brain and user
	ChatBot orion(&brain, &user);

	// have Orion say hi by name
	orion.Greet();

	// holds the menu option the user picks
	int choice = 0;

	// keep showing the menu until the user picks Exit
	while (choice != 6)
	{
		// print the menu options
		ShowMenu();

		// get a valid menu number from the user
		choice = GetMenuChoice(1, 6);

		// run the option the user picked
		switch (choice)
		{
		// chat with Orion
		case 1:
			// start the chat
			orion.Chat();
			// leave the switch
			break;

		// teach Orion something new
		case 2:
			// start teach mode
			orion.Teach();
			// leave the switch
			break;

		// see what Orion knows
		case 3:
			// print everything Orion knows
			orion.ShowKnowledge();
			// leave the switch
			break;

		// see the user's profile
		case 4:
			// print the profile
			orion.ShowProfile();
			// leave the switch
			break;

		// see the chat history
		case 5:
			// print the history
			orion.ShowHistory();
			// leave the switch
			break;

		// close the program
		case 6:
			// say goodbye before the program closes
			std::cout << "Orion: See you later, " << user.GetName() << "!\n";
			// leave the switch
			break;
		}
	}

	// end the program
	return 0;
}
