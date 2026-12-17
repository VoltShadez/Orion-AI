#include "Profiles.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include "Input.h"

// loads every profile from the profiles file, or from the old main user file the first time, and gives back true if any loaded
bool Profiles::Load()
{
	// start with an empty list
	users.clear();

	// open the profiles file to read from
	std::ifstream file(PROFILES_FILE);

	// check if the profiles file didn't open, like the first time profiles are used
	if (!file.is_open())
	{
		// holds the main user from before there were profiles
		User oldUser;

		// try to load the main user from the old file
		if (oldUser.Load(MAIN_USER_FILE))
		{
			// mark them as a saved profile
			oldUser.SetMainUser(true);

			// add the old main user as the first profile
			Update(oldUser);

			// save them to the new profiles file so they're kept
			Save();
		}

		// give back true if the old main user was found
		return !users.empty();
	}

	// holds the name line
	std::string name;

	// holds the message count line
	std::string countLine;

	// holds the last login line
	std::string lastLogin;

	// read three lines at a time, one profile at a time, until the file runs out
	while (std::getline(file, name) && std::getline(file, countLine) && std::getline(file, lastLogin))
	{
		// skip profiles that don't have a name
		if (name.empty())
		{
			// go to the next profile
			continue;
		}

		// make a user for this profile
		User user;

		// set their name
		user.SetName(name);

		// set when they last talked to Orion
		user.SetLastLogin(lastLogin);

		// mark them as a saved profile
		user.SetMainUser(true);

		// try to turn the message count into a number
		try
		{
			// set their message count
			user.SetMessageCount(std::stoi(countLine));
		}
		// runs when the message count isn't a number
		catch (const std::invalid_argument&)
		{
			// start the count over at zero
			user.SetMessageCount(0);
		}
		// runs when the message count is too big
		catch (const std::out_of_range&)
		{
			// start the count over at zero
			user.SetMessageCount(0);
		}

		// add the profile to the list
		users.push_back(user);
	}

	// close the file now that we're done reading
	file.close();

	// give back true if any profiles loaded
	return !users.empty();
}

// saves every profile to the profiles file
void Profiles::Save() const
{
	// open the profiles file to write to, which replaces what was in it before
	std::ofstream file(PROFILES_FILE);

	// check if the file didn't open
	if (!file.is_open())
	{
		// let the user know the profiles couldn't be saved
		std::cout << "Orion: I couldn't save the profiles to " << PROFILES_FILE << ".\n";

		// stop here since there's no file to write to
		return;
	}

	// go through every saved user
	for (const User& user : users)
	{
		// write their name, message count and last login, one per line
		file << user.GetName() << "\n" << user.GetMessageCount() << "\n" << user.GetLastLogin() << "\n";
	}

	// close the file now that we're done
	file.close();
}

// gives back how many profiles are saved
int Profiles::GetCount() const
{
	// send back the size of the list
	return (int)users.size();
}

// gives back the profile at a spot in the list
const User& Profiles::GetUser(int index) const
{
	// send back the user at that spot
	return users[index];
}

// gives back the spot of the profile with this name, or -1 if there isn't one
int Profiles::Find(const std::string& name) const
{
	// go through every saved user
	for (int i = 0; i < (int)users.size(); i++)
	{
		// check if the names match, not caring about capital letters
		if (ToLower(users[i].GetName()) == ToLower(name))
		{
			// send back where they are
			return i;
		}
	}

	// nobody has that name
	return -1;
}

// gives back the spot of the profile that talked to Orion most recently, or -1 if there are none
int Profiles::MostRecent() const
{
	// start out with nobody picked
	int newest = -1;

	// go through every saved user
	for (int i = 0; i < (int)users.size(); i++)
	{
		// check if this is the first user or their last login is later, since dates like 2026-12-17 15:45 sort in order
		if (newest == -1 || users[i].GetLastLogin() > users[newest].GetLastLogin())
		{
			// remember this user as the newest so far
			newest = i;
		}
	}

	// send back the newest user's spot
	return newest;
}

// saves the newest info for a user, replacing their old profile or adding them if they're new
void Profiles::Update(const User& user)
{
	// look for this user in the list
	int spot = Find(user.GetName());

	// check if they're already saved
	if (spot != -1)
	{
		// replace their old info with the new info
		users[spot] = user;
	}
	else
	{
		// add them as a new profile
		users.push_back(user);
	}
}
