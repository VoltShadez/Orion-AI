#pragma once
#include <string>
#include <vector>
#include "Brain.h"
#include "User.h"

// runs the conversation and connects the Brain and the User
class ChatBot
{
private:
	// points to Orion's brain so the ChatBot can use what it knows
	Brain* brain;

	// points to the user so the ChatBot can greet them and count messages
	User* user;

	// every line said during the chat, in order
	std::vector<std::string> history;

	// backup replies Orion uses when it doesn't know an answer
	std::vector<std::string> defaultReplies;

	// which backup reply to use next
	int nextDefault;

	// gives back the next backup reply and moves to the one after it
	std::string GetDefaultReply();

	// checks if the user typed exit, no matter how they capitalized it
	bool IsExit(const std::string& message) const;

	// asks if the user wants to teach Orion a message he doesn't know, and gives back true if he learned it
	bool TeachFromChat(const std::string& message);

	// saves a line to the chat history
	void SaveToHistory(const std::string& line);

public:
	// makes a ChatBot that uses the brain and user passed in
	ChatBot(Brain* newBrain, User* newUser);

	// says hi to the user by name
	void Greet() const;

	// chats with the user until they type exit
	void Chat();

	// lets the user teach Orion a new keyword and reply
	void Teach();

	// prints every keyword and reply Orion knows
	void ShowKnowledge() const;

	// prints the user's name and message count
	void ShowProfile() const;

	// prints everything said during the chat and asks if the user wants to clear it
	void ShowHistory();

	// lets the user pick something for Orion to forget
	void Forget();
};
