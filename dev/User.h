#pragma once
#include <string>

// holds info about the person talking to Orion
class User
{
private:
	// the user's name
	std::string name;

	// how many messages the user has sent
	int messageCount;

public:
	// makes a user with no name and no messages yet
	User();

	// sets the user's name
	void SetName(const std::string& newName);

	// gives back the user's name
	std::string GetName() const;

	// adds one to the user's message count
	void AddMessage();

	// gives back how many messages the user has sent
	int GetMessageCount() const;
};
