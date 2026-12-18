#pragma once
#include <string>

// the file Orion saved his main user to before there were profiles, only read now to bring that user over
const std::string MAIN_USER_FILE = "mainuser.txt";

// holds info about the person talking to Orion
class User
{
private:
	// the user's name
	std::string name;

	// how many messages the user has sent
	int messageCount;

	// the date and time the user last talked to Orion
	std::string lastLogin;

	// true if this is Orion's main user
	bool mainUser;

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

	// sets how many messages the user has sent, used when loading a profile
	void SetMessageCount(int count);

	// gives back the date and time the user last talked to Orion
	std::string GetLastLogin() const;

	// sets the date and time the user last talked to Orion
	void SetLastLogin(const std::string& login);

	// gives back true if this is Orion's main user
	bool IsMainUser() const;

	// sets whether this is Orion's main user
	void SetMainUser(bool isMain);

	// saves the user's name, message count and last login to a file
	void Save(const std::string& fileName) const;

	// loads the user's name, message count and last login from a file, and gives back true if it worked
	bool Load(const std::string& fileName);
};
