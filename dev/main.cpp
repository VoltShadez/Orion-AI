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

// figures out who's talking to Orion, using the saved main user if there is one
void SetUpUser(User& user)
{
	// try to load the main user, and check if there is one
	if (user.Load(MAIN_USER_FILE))
	{
		// ask if the main user is the one talking
		std::cout << "Orion: Yo, is this " << user.GetName() << "? Type y for yes or n for no: ";

		// check if it's the main user
		if (GetYesNo())
		{
			// mark them as the main user
			user.SetMainUser(true);

			// stop here since we know who it is
			return;
		}

		// start over with a blank user since it's somebody else
		user = User();

		// ask the guest's name
		user.SetName(AskName());

		// stop here, guests don't get saved
		return;
	}

	// let the user know this is the first time Orion is meeting anyone
	std::cout << "Orion: Looks like this is my first time meeting anybody.\n";

	// ask the user's name
	user.SetName(AskName());

	// ask if this person is Orion's main user
	std::cout << "Orion: Are you my main user? Type y for yes or n for no: ";

	// save their answer
	user.SetMainUser(GetYesNo());
}

int main()
{
	// Orion's brain that holds everything it knows
	Brain brain;

	// the person talking to Orion
	User user;

	// seed the random numbers so Orion's replies change every run
	srand(static_cast<unsigned int>(time(nullptr)));

	// load everything the user taught Orion before
	brain.Load();

	// print a starting message so we know the project runs
	std::cout << "Orion is starting up...\n";

	// figure out who's talking to Orion
	SetUpUser(user);

	// make the ChatBot and give it the addresses of the brain and user
	ChatBot orion(&brain, &user);

	// have Orion say hi by name
	orion.Greet();

	// check if this is the main user
	if (user.IsMainUser())
	{
		// save that the main user just logged in
		user.SetLastLogin(GetNow());

		// save the main user so they're remembered next time
		user.Save(MAIN_USER_FILE);
	}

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

			// check if this is the main user
			if (user.IsMainUser())
			{
				// save the main user so their message count is kept
				user.Save(MAIN_USER_FILE);
			}
			// leave the switch
			break;
		}
	}

	// end the program
	return 0;
}
