#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Brain.h"
#include "User.h"
#include "Profiles.h"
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

	// option to make a new profile
	std::cout << "7. New profile\n";

	// option to switch to a saved profile
	std::cout << "8. Load profile\n";

	// option to close the program
	std::cout << "9. Exit\n";

	// ask the user to pick an option
	std::cout << "Type the number of what you want to do (1-9): ";
}

// figures out who's talking to Orion by showing the saved profiles, or meeting someone new the first time
void SetUpUser(User& user, Profiles& profiles)
{
	// check if there are no saved profiles yet
	if (profiles.GetCount() == 0)
	{
		// let the user know this is the first time Orion is meeting anyone
		std::cout << "Orion: Looks like this is my first time meeting anybody.\n";

		// ask the user's name
		user.SetName(AskName());

		// ask if Orion should save a profile for them
		std::cout << "Orion: Want me to save a profile so I remember you? Type y for yes or n for no: ";

		// save their answer
		user.SetMainUser(GetYesNo());

		// stop here since there's nobody else to pick from
		return;
	}

	// find the profile that talked to Orion last so it shows first
	int newest = profiles.MostRecent();

	// holds which saved profile goes with each number on the list
	std::vector<int> order;

	// put the newest profile first
	order.push_back(newest);

	// go through every saved profile
	for (int i = 0; i < profiles.GetCount(); i++)
	{
		// check if this isn't the newest one, since it's already on the list
		if (i != newest)
		{
			// add it after the newest one
			order.push_back(i);
		}
	}

	// ask who's talking
	std::cout << "\nOrion: Who's talking to me?\n";

	// go through the list in order
	for (int i = 0; i < (int)order.size(); i++)
	{
		// get the profile for this number
		const User& saved = profiles.GetUser(order[i]);

		// show its number, name and when they last talked
		std::cout << (i + 1) << ". " << saved.GetName() << " (last time we talked: " << saved.GetLastLogin() << ")\n";
	}

	// the number for making a new profile
	int newNumber = (int)order.size() + 1;

	// the number for just visiting
	int guestNumber = newNumber + 1;

	// show the option to make a new profile
	std::cout << newNumber << ". Make a new profile\n";

	// show the option to just visit without saving
	std::cout << guestNumber << ". Just visiting\n";

	// ask them to pick
	std::cout << "Type the number of who you are (1-" << guestNumber << "): ";

	// get a valid number
	int pick = GetNumber(1, guestNumber);

	// check if they picked a saved profile
	if (pick < newNumber)
	{
		// load that profile
		user = profiles.GetUser(order[pick - 1]);

		// make sure it's marked as a saved profile
		user.SetMainUser(true);

		// stop here since we know who it is
		return;
	}

	// ask their name
	user.SetName(AskName());

	// check if they picked just visiting
	if (pick == guestNumber)
	{
		// guests don't get saved
		user.SetMainUser(false);

		// stop here
		return;
	}

	// look for a profile that already has this name
	int spot = profiles.Find(user.GetName());

	// check if that name is already saved
	if (spot != -1)
	{
		// let them know Orion is loading it instead of making a copy
		std::cout << "Orion: I already have a profile for " << profiles.GetUser(spot).GetName() << ", so I'll load that one.\n";

		// load the saved profile
		user = profiles.GetUser(spot);

		// make sure it's marked as a saved profile
		user.SetMainUser(true);

		// stop here
		return;
	}

	// mark them as a saved profile
	user.SetMainUser(true);
}

int main()
{
	// Orion's brain that holds everything it knows
	Brain brain;

	// every profile Orion has saved
	Profiles profiles;

	// the person talking to Orion
	User user;

	// seed the random numbers so Orion's replies change every run
	srand(static_cast<unsigned int>(time(nullptr)));

	// load everything the user taught Orion before
	brain.Load();

	// load every saved profile
	profiles.Load();

	// print a starting message so we know the project runs
	std::cout << "Orion is starting up...\n";

	// figure out who's talking to Orion
	SetUpUser(user, profiles);

	// make the ChatBot and give it the addresses of the brain, user and profiles
	ChatBot orion(&brain, &user, &profiles);

	// have Orion say hi by name
	orion.Greet();

	// save that this user just logged in, if they have a profile
	orion.LogIn();

	// holds the menu option the user picks
	int choice = 0;

	// keep showing the menu until the user picks Exit
	while (choice != 9)
	{
		// print the menu options
		ShowMenu();

		// get a valid menu number from the user
		choice = GetNumber(1, 9);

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

		// make a new profile
		case 7:
			// start making a new profile
			orion.NewProfile();
			// leave the switch
			break;

		// switch to a saved profile
		case 8:
			// show the saved profiles to pick from
			orion.LoadProfile();
			// leave the switch
			break;

		// close the program
		case 9:
			// have Orion say bye before the program closes
			orion.SayBye();

			// save the user's profile so their message count is kept
			orion.SaveProfile();
			// leave the switch
			break;
		}
	}

	// end the program
	return 0;
}
