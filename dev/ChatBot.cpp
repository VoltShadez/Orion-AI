#include <iostream>
#include <cctype>
#include "ChatBot.h"
#include "Input.h"

// makes a ChatBot that uses the brain and user passed in
ChatBot::ChatBot(Brain* newBrain, User* newUser)
	// store the pointers and start at the first backup reply
	: brain(newBrain), user(newUser), nextDefault(0)
{
	// first backup reply
	defaultReplies.push_back("I'm not sure what you mean. You can teach me from the menu!");

	// second backup reply
	defaultReplies.push_back("Hmm, I don't know that one yet.");

	// third backup reply
	defaultReplies.push_back("That's new to me. Want to teach me?");
}

// gives back the next backup reply and moves to the one after it
std::string ChatBot::GetDefaultReply()
{
	// grab the backup reply we're on
	std::string reply = defaultReplies[nextDefault];

	// move to the next one, and loop back to the start after the last one
	nextDefault = (nextDefault + 1) % static_cast<int>(defaultReplies.size());

	// send the reply back
	return reply;
}

// says hi to the user by name
void ChatBot::Greet() const
{
	// greet the user using their name
	std::cout << "Orion: Hey " << user->GetName() << ", I'm Orion. Nice to meet you!\n";
}

// chats with the user until they type exit
void ChatBot::Chat()
{
	// tell the user how to get back to the menu
	std::cout << "\nYou're chatting with Orion. Type anything to talk, or type exit to go back to the menu.\n\n";

	// holds whatever the user types
	std::string message;

	// keep chatting until the user types exit
	while (true)
	{
		// show a prompt with the user's name
		std::cout << user->GetName() << ": ";

		// read the whole line the user typed
		std::getline(std::cin, message);

		// make a copy of the message so it can be changed to lowercase
		std::string lowerMessage = message;

		// go through every letter in the message copy
		for (char& letter : lowerMessage)
		{
			// change the letter to lowercase
			letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
		}

		// check if the user wants to go back to the menu, no matter how they capitalized it
		if (lowerMessage == "exit")
		{
			// leave the chat loop
			break;
		}

		// count this message for the user's profile
		user->AddMessage();

		// save what the user said to the history
		history.push_back(user->GetName() + ": " + message);

		// look for a response that matches what the user typed
		const Response* match = brain->FindMatch(message);

		// holds what Orion will say back
		std::string reply;

		// check if Orion found a match
		if (match != nullptr)
		{
			// use the reply Orion found
			reply = match->GetReply();
		}
		else
		{
			// let the user know Orion doesn't know this one and ask if they want to teach him
			std::cout << "Orion: I don't know that one yet. Want to teach me? Type y for yes or n for no: ";

			// keep asking until the user says yes or no, and check if they said yes
			if (GetYesNo())
			{
				// ask what Orion should say back next time
				std::cout << "Orion: What should I say when someone says \"" << message << "\"? ";

				// read the reply the user wants Orion to use
				std::getline(std::cin, reply);

				// make sure the user actually typed a reply
				if (!reply.empty())
				{
					// teach Orion the message as a new keyword with the reply
					brain->AddResponse(message, reply);

					// let the user know Orion learned it
					std::cout << "Orion: Got it! I'll remember that.\n";

					// save that Orion learned something to the history
					history.push_back("Orion: (learned \"" + message + "\")");

					// skip the rest and wait for the next message
					continue;
				}
			}

			// use a backup reply since Orion didn't learn anything
			reply = GetDefaultReply();
		}

		// print what Orion says
		std::cout << "Orion: " << reply << "\n";

		// save what Orion said to the history
		history.push_back("Orion: " + reply);
	}
}

// lets the user teach Orion a new keyword and reply
void ChatBot::Teach()
{
	// holds the keyword the user wants to teach
	std::string keyword;

	// holds the reply that goes with the keyword
	std::string reply;

	// ask for the keyword
	std::cout << "\nType the word or phrase Orion should listen for: ";

	// read the keyword
	std::getline(std::cin, keyword);

	// ask for the reply
	std::cout << "Type what Orion should say back: ";

	// read the reply
	std::getline(std::cin, reply);

	// make sure neither one was left empty
	if (keyword.empty() || reply.empty())
	{
		// let the user know nothing was saved
		std::cout << "Orion: I need both a word and a reply to learn something.\n";

		// stop here without teaching anything
		return;
	}

	// check if Orion already knows this keyword
	int spot = brain->FindKeyword(keyword);

	// check if Orion found it in his brain
	if (spot != -1)
	{
		// show what Orion says now and ask if the user wants to change it
		std::cout << "Orion: I already know \"" << brain->GetResponse(spot).GetKeyword() << "\". Right now I say \"" << brain->GetResponse(spot).GetReply() << "\". Want me to say your new reply instead? Type y for yes or n for no: ";

		// check if the user said yes
		if (GetYesNo())
		{
			// swap the old reply for the new one
			brain->UpdateReply(spot, reply);

			// let the user know Orion updated it
			std::cout << "Orion: Done. Now I'll say \"" << reply << "\".\n";
		}
		else
		{
			// let the user know nothing changed
			std::cout << "Orion: Okay, I'll keep saying what I said before.\n";
		}

		// stop here so Orion doesn't learn the same keyword twice
		return;
	}

	// add the new keyword and reply to Orion's brain
	brain->AddResponse(keyword, reply);

	// let the user know Orion learned it
	std::cout << "Orion: Got it! Now I know how to answer \"" << keyword << "\".\n";
}

// prints every keyword and reply Orion knows
void ChatBot::ShowKnowledge() const
{
	// print a title
	std::cout << "\n===== WHAT ORION KNOWS =====\n";

	// check if Orion doesn't know anything yet
	if (brain->GetCount() == 0)
	{
		// let the user know Orion's brain is empty
		std::cout << "Orion doesn't know anything yet. Teach him from the menu!\n";

		// stop here since there's nothing to print
		return;
	}

	// go through every response in the brain
	for (int i = 0; i < brain->GetCount(); ++i)
	{
		// print a number, then the keyword and the reply that goes with it
		std::cout << i + 1 << ". " << brain->GetResponse(i).GetKeyword() << " -> " << brain->GetResponse(i).GetReply() << "\n";
	}

	// show the total at the bottom
	std::cout << "Total: " << brain->GetCount() << "\n";
}

// prints the user's name and message count
void ChatBot::ShowProfile() const
{
	// print a title
	std::cout << "\n===== YOUR PROFILE =====\n";

	// print the user's name
	std::cout << "Name: " << user->GetName() << "\n";

	// print how many messages they've sent
	std::cout << "Messages sent: " << user->GetMessageCount() << "\n";
}

// prints everything said during the chat
void ChatBot::ShowHistory() const
{
	// print a title
	std::cout << "\n===== CHAT HISTORY =====\n";

	// check if nothing has been said yet
	if (history.empty())
	{
		// let the user know the history is empty
		std::cout << "No messages yet. Pick 1 from the menu to start chatting with Orion!\n";

		// stop here since there's nothing to print
		return;
	}

	// go through every line in the history
	for (size_t i = 0; i < history.size(); ++i)
	{
		// print the line
		std::cout << history[i] << "\n";
	}
}

// lets the user pick something for Orion to forget
void ChatBot::Forget()
{
	// show everything Orion knows with numbers next to them
	ShowKnowledge();

	// check if there's nothing to forget
	if (brain->GetCount() == 0)
	{
		// stop here since there's nothing to remove
		return;
	}

	// ask which one to forget
	std::cout << "\nType the number Orion should forget, or 0 to cancel: ";

	// get a number between 0 and how many responses Orion knows
	int pick = GetNumber(0, brain->GetCount());

	// check if the user changed their mind
	if (pick == 0)
	{
		// let the user know nothing was removed
		std::cout << "Orion: Okay, I'll keep everything.\n";

		// stop here without removing anything
		return;
	}

	// remember the keyword before it gets removed so we can show it
	std::string keyword = brain->GetResponse(pick - 1).GetKeyword();

	// remove the response the user picked, and subtract 1 since the list starts at 0
	brain->RemoveResponse(pick - 1);

	// let the user know Orion forgot it
	std::cout << "Orion: Done. I forgot \"" << keyword << "\".\n";
}
