#include "User.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

// makes a user with no name and no messages yet
User::User()
	// start with an empty name, zero messages, no last login and not the main user
	: name(""), messageCount(0), lastLogin(""), mainUser(false)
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
	messageCount++;
}

// gives back how many messages the user has sent
int User::GetMessageCount() const
{
	// send the stored count back
	return messageCount;
}

// sets how many messages the user has sent, used when loading a profile
void User::SetMessageCount(int count)
{
	// store the count that was passed in
	messageCount = count;
}

// gives back the date and time the user last talked to Orion
std::string User::GetLastLogin() const
{
	// send the stored last login back
	return lastLogin;
}

// sets the date and time the user last talked to Orion
void User::SetLastLogin(const std::string& login)
{
	// store the last login that was passed in
	lastLogin = login;
}

// gives back true if this is Orion's main user
bool User::IsMainUser() const
{
	// send back whether this is the main user
	return mainUser;
}

// sets whether this is Orion's main user
void User::SetMainUser(bool isMain)
{
	// store whether this is the main user
	mainUser = isMain;
}

// saves the user's name, message count and last login to a file
void User::Save(const std::string& fileName) const
{
	// open the file to write to, which replaces what was in it before
	std::ofstream file(fileName);

	// check if the file didn't open
	if (!file.is_open())
	{
		// let the user know their profile couldn't be saved
		std::cout << "Orion: I couldn't save your profile to " << fileName << ".\n";

		// stop here since there's no file to write to
		return;
	}

	// write the name on the first line
	file << name << "\n";

	// write the message count on the second line
	file << messageCount << "\n";

	// write the last login on the third line
	file << lastLogin << "\n";

	// close the file now that we're done
	file.close();
}

// loads the user's name, message count and last login from a file, and gives back true if it worked
bool User::Load(const std::string& fileName)
{
	// open the file to read from
	std::ifstream file(fileName);

	// check if the file didn't open, like the first time Orion ever runs
	if (!file.is_open())
	{
		// nothing was loaded
		return false;
	}

	// holds the message count line before it gets turned into a number
	std::string countLine;

	// read the name, the message count and the last login, one line each
	std::getline(file, name);
	std::getline(file, countLine);
	std::getline(file, lastLogin);

	// close the file now that we're done reading
	file.close();

	// check if the file didn't have a name in it
	if (name.empty())
	{
		// nothing useful was loaded
		return false;
	}

	// try to turn the message count into a number
	try
	{
		// store the message count
		messageCount = std::stoi(countLine);
	}
	// runs when the message count isn't a number
	catch (const std::invalid_argument&)
	{
		// start the count over at zero
		messageCount = 0;
	}
	// runs when the message count is too big
	catch (const std::out_of_range&)
	{
		// start the count over at zero
		messageCount = 0;
	}

	// the profile loaded
	return true;
}
