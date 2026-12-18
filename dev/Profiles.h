#pragma once
#include <string>
#include <vector>
#include "User.h"

// the file Orion saves every profile to
const std::string PROFILES_FILE = "profiles.txt";

// holds every saved profile so Orion can remember more than one person
class Profiles
{
private:
	// every saved user
	std::vector<User> users;

public:
	// loads every profile from the profiles file, or from the old main user file the first time, and gives back true if any loaded
	bool Load();

	// saves every profile to the profiles file
	void Save() const;

	// gives back how many profiles are saved
	int GetCount() const;

	// gives back the profile at a spot in the list
	const User& GetUser(int index) const;

	// gives back the spot of the profile with this name, or -1 if there isn't one
	int Find(const std::string& name) const;

	// gives back the spot of the profile that talked to Orion most recently, or -1 if there are none
	int MostRecent() const;

	// saves the newest info for a user, replacing their old profile or adding them if they're new
	void Update(const User& user);
};
