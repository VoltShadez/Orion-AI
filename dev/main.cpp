#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Brain.h"
#include "User.h"
#include "ChatBot.h"
#include "Input.h"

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

	// option to make Orion forget something he learned
	std::cout << "6. Make Orion forget something\n";

	// option to close the program
	std::cout << "7. Exit\n";

	// ask the user to pick an option
	std::cout << "Type the number of what you want to do (1-7): ";
}

int main()
{
	// Orion's brain that holds everything it knows
	Brain brain;

	// the person talking to Orion
	User user;

	// seed the random numbers so Orion's replies change every run
	srand(static_cast<unsigned int>(time(nullptr)));

	// try to load everything Orion learned before, and check if there was nothing to load
	if (!brain.Load())
	{
		// teach Orion how to answer a greeting
		brain.AddResponse("hello", "Yo! What's good?");

		// teach Orion how to answer when asked how he's doing
		brain.AddResponse("how are you", "I'm chillin, thanks for asking! You good?");

		// teach Orion how to say goodbye
		brain.AddResponse("bye", "Later!");

		// save the starter responses so they're there next time
		brain.Save();
	}

	// print a starting message so we know the project runs
	std::cout << "Orion is starting up...\n";

	// holds the name the user types
	std::string name;

	// ask the user for their name
	std::cout << "What's your name? (press Enter to skip) ";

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
	while (choice != 7)
	{
		// print the menu options
		ShowMenu();

		// get a valid menu number from the user
		choice = GetNumber(1, 7);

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

		// make Orion forget something
		case 6:
			// start forget mode
			orion.Forget();
			// leave the switch
			break;

		// close the program
		case 7:
			// have Orion say bye before the program closes
			orion.SayBye();
			// leave the switch
			break;
		}
	}

	// end the program
	return 0;
}
