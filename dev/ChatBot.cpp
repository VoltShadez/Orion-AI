#include <iostream>
#include <cctype>
#include <cstring>
#include <cstdlib>
#include "ChatBot.h"
#include "Input.h"

// makes a ChatBot that uses the brain and user passed in
ChatBot::ChatBot(Brain* newBrain, User* newUser)
	// store the pointers to the brain and user
	: brain(newBrain), user(newUser)
{
	// first backup reply
	defaultReplies.push_back("Hmm, I'm not sure what you mean. You can teach me from the menu!");

	// second backup reply
	defaultReplies.push_back("Ngl, I don't know that one yet.");

	// third backup reply
	defaultReplies.push_back("That's new to me. Wanna teach me?");

	// fourth backup reply
	defaultReplies.push_back("You lost me on that one, my bad.");

	// fifth backup reply
	defaultReplies.push_back("I got nothing for that one yet.");

	// sixth backup reply
	defaultReplies.push_back("Haha, I'll have to learn that one.");
}

// gives back a random backup reply
std::string ChatBot::GetDefaultReply()
{
	// pick a random spot in the backup replies
	int pick = rand() % static_cast<int>(defaultReplies.size());

	// send back the reply at that spot
	return defaultReplies[pick];
}

// checks if the user typed exit, no matter how they capitalized it
bool ChatBot::IsExit(const std::string& message) const
{
	// compare the message to exit without caring about capital letters, 0 means they match
	return _stricmp(message.c_str(), "exit") == 0;
}

// asks if the user wants to teach Orion a message he doesn't know, and gives back true if he learned it
bool ChatBot::TeachFromChat(const std::string& message)
{
	// let the user know Orion doesn't know this one and ask if they want to teach him
	std::cout << "Orion: Hmm, I don't know that one yet. Wanna teach me? Type y for yes or n for no: ";

	// check if the user said no
	if (!GetYesNo())
	{
		// Orion didn't learn anything
		return false;
	}

	// ask what Orion should say back next time
	std::cout << "Orion: What should I say when someone says \"" << message << "\"? ";

	// holds the reply the user wants Orion to use
	std::string reply;

	// read the reply, and stop teaching if the input closed
	if (!std::getline(std::cin, reply))
	{
		// Orion didn't learn anything
		return false;
	}

	// check if the user left the reply empty
	if (reply.empty())
	{
		// Orion didn't learn anything
		return false;
	}

	// teach Orion the message as a new keyword with the reply
	brain->AddResponse(message, reply);

	// save Orion's brain so he remembers it next time
	brain->Save();

	// let the user know Orion learned it
	std::cout << "Orion: Bet, I'll remember that.\n";

	// save that Orion learned something to the history
	SaveToHistory("Orion: (learned \"" + message + "\")");

	// Orion learned it
	return true;
}

// saves a line to the chat history
void ChatBot::SaveToHistory(const std::string& line)
{
	// add the line to the end of the history
	history.push_back(line);
}

// says hi to the user by name
void ChatBot::Greet() const
{
	// check if the main user has talked to Orion before
	if (user->IsMainUser() && !user->GetLastLogin().empty())
	{
		// welcome them back with their message count and when they last talked
		std::cout << "Orion: Welcome back " << user->GetName() << "! You've sent me " << user->GetMessageCount() << " messages. Last time we talked was " << user->GetLastLogin() << ".\n";

		// stop here since they already got a greeting
		return;
	}

	// pick a random number from 0 to 2 for which greeting to use
	int pick = rand() % 3;

	// check if it's the first greeting
	if (pick == 0)
	{
		// first greeting
		std::cout << "Orion: Yo " << user->GetName() << ", what's good? I'm Orion.\n";
	}
	// check if it's the second greeting
	else if (pick == 1)
	{
		// second greeting
		std::cout << "Orion: Hey " << user->GetName() << "! Orion here, what's up?\n";
	}
	else
	{
		// third greeting
		std::cout << "Orion: What's up " << user->GetName() << ", I'm Orion. Let's talk.\n";
	}
}

// says bye to the user by name
void ChatBot::SayBye() const
{
	// pick a random number from 0 to 2 for which goodbye to use
	int pick = rand() % 3;

	// check if it's the first goodbye
	if (pick == 0)
	{
		// first goodbye
		std::cout << "Orion: Aight, later " << user->GetName() << "!\n";
	}
	// check if it's the second goodbye
	else if (pick == 1)
	{
		// second goodbye
		std::cout << "Orion: Peace out " << user->GetName() << ", hit me up anytime.\n";
	}
	else
	{
		// third goodbye
		std::cout << "Orion: Catch you later " << user->GetName() << "!\n";
	}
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

		// read the whole line the user typed, and check if the input closed
		if (!std::getline(std::cin, message))
		{
			// move to a new line so the next text doesn't print on the prompt
			std::cout << "\n";

			// leave the chat loop since there's nothing left to read
			break;
		}

		// check if the user wants to go back to the menu
		if (IsExit(message))
		{
			// leave the chat loop
			break;
		}

		// count this message for the user's profile
		user->AddMessage();

		// check if this is the main user
		if (user->IsMainUser())
		{
			// save the main user right away so closing the window doesn't lose the count
			user->Save(MAIN_USER_FILE);
		}

		// save what the user said to the history
		SaveToHistory(user->GetName() + ": " + message);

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
			// ask the user to teach Orion, and skip to the next message if he learned it
			if (TeachFromChat(message))
			{
				// wait for the next message
				continue;
			}

			// use a backup reply since Orion didn't learn anything
			reply = GetDefaultReply();
		}

		// print what Orion says
		std::cout << "Orion: " << reply << "\n";

		// save what Orion said to the history
		SaveToHistory("Orion: " + reply);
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

	// read the keyword, and check if the input closed
	if (!std::getline(std::cin, keyword))
	{
		// move to a new line so the next text doesn't print on the prompt
		std::cout << "\n";

		// stop here without teaching anything
		return;
	}

	// ask for the reply
	std::cout << "Type what Orion should say back: ";

	// read the reply, and check if the input closed
	if (!std::getline(std::cin, reply))
	{
		// move to a new line so the next text doesn't print on the prompt
		std::cout << "\n";

		// stop here without teaching anything
		return;
	}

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

			// save Orion's brain so the new reply sticks
			brain->Save();

			// let the user know Orion updated it
			std::cout << "Orion: Got you. Now I'll say \"" << reply << "\".\n";
		}
		else
		{
			// let the user know nothing changed
			std::cout << "Orion: Cool, I'll keep it how it was.\n";
		}

		// stop here so Orion doesn't learn the same keyword twice
		return;
	}

	// add the new keyword and reply to Orion's brain
	brain->AddResponse(keyword, reply);

	// save Orion's brain so he remembers it next time
	brain->Save();

	// let the user know Orion learned it
	std::cout << "Orion: Bet! Now I know what to say to \"" << keyword << "\".\n";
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

	// print whether they're Orion's main user
	std::cout << "Main user: " << (user->IsMainUser() ? "Yes" : "No, just visiting") << "\n";
}

// prints everything said during the chat and asks if the user wants to clear it
void ChatBot::ShowHistory()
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

	// show how many lines are in the history
	std::cout << "Total lines: " << history.size() << "\n";

	// ask if the user wants to clear the history
	std::cout << "\nDo you want to clear the chat history? Type y for yes or n for no: ";

	// check if the user said yes
	if (GetYesNo())
	{
		// remove every line from the history
		history.clear();

		// let the user know the history was cleared
		std::cout << "Orion: Chat history cleared.\n";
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

	// save Orion's brain so he stays forgotten next time
	brain->Save();

	// let the user know Orion forgot it
	std::cout << "Orion: Done, I forgot \"" << keyword << "\". Like it never happened.\n";
}
