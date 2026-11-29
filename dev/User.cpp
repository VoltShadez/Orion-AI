#include "User.h"

// makes a user with no name and no messages yet
User::User()
	// start with an empty name and zero messages
	: name(""), messageCount(0)
{
}

// sets the user's name
void User::SetName(const std::string& newName)
{
	// store the name that was passed in
	name = newName;
}

// gives back the user's name
std::string User::GetName() const
{
	// send the stored name back
	return name;
}

// adds one to the user's message count
void User::AddMessage()
{
	// increase the count by one
	messageCount + 1;
}

// gives back how many messages the user has sent
int User::GetMessageCount() const
{
	// send the stored count back
	return messageCount;
}
