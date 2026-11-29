#include <iostream>
#include "ChatBot.h"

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
	std::cout << "\nType something to talk to Orion, or type exit to go back to the menu.\n\n";

	// holds whatever the user types
	std::string message;

	// keep chatting until the user types exit
	while (true)
	{
		// show a prompt with the user's name
		std::cout << user->GetName() << ": ";

		// read the whole line the user typed
		std::getline(std::cin, message);

		// check if the user wants to go back to the menu
		if (message == "exit")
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
			// use a backup reply since nothing matched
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
	std::cout << "\nWhat word or phrase should I listen for? ";

	// read the keyword
	std::getline(std::cin, keyword);

	// ask for the reply
	std::cout << "What should I say back? ";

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

	// go through every response in the brain
	for (int i = 0; i < brain->GetCount(); ++i)
	{
		// print the keyword and the reply that goes with it
		std::cout << brain->GetResponse(i).GetKeyword() << " -> " << brain->GetResponse(i).GetReply() << "\n";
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
		std::cout << "No messages yet.\n";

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
