#include "Brain.h"
#include <cctype>
#include <fstream>
#include <iostream>

// teaches Orion a new keyword and reply
void Brain::AddResponse(const std::string& keyword, const std::string& reply)
{
	// make a new Response and add it to the end of the vector
	responses.push_back(Response(keyword, reply));
}

// finds a response that matches the message, or gives back nullptr if nothing matches
const Response* Brain::FindMatch(const std::string& message) const
{
	// go through every response Orion knows
	for (size_t i = 0; i < responses.size(); ++i)
	{
		// check if this response's keyword shows up in the message
		if (responses[i].Matches(message))
		{
			// give back the address of the matching response
			return &responses[i];
		}
	}

	// nothing matched, so give back nullptr
	return nullptr;
}

// gives back how many responses Orion knows
int Brain::GetCount() const
{
	// turn the vector size into an int and send it back
	return static_cast<int>(responses.size());
}

// gives back the response at a spot in the list
const Response& Brain::GetResponse(int index) const
{
	// send back the response stored at that index
	return responses[index];
}

// removes the response at a spot in the list
void Brain::RemoveResponse(int index)
{
	// make sure the spot is actually in the list before removing anything
	if (index < 0 || index >= GetCount())
	{
		// stop here since there's nothing at that spot
		return;
	}

	// remove the response at that spot
	responses.erase(responses.begin() + index);
}

// gives back the spot of a keyword Orion already knows, or -1 if he doesn't know it
int Brain::FindKeyword(const std::string& keyword) const
{
	// make a copy of the keyword so it can be changed to lowercase
	std::string lowerKeyword = keyword;

	// go through every letter in the keyword copy
	for (char& letter : lowerKeyword)
	{
		// change the letter to lowercase
		letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
	}

	// go through every response Orion knows
	for (int i = 0; i < GetCount(); ++i)
	{
		// grab a copy of this response's keyword
		std::string known = responses[i].GetKeyword();

		// go through every letter in the known keyword
		for (char& letter : known)
		{
			// change the letter to lowercase
			letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
		}

		// check if it's the same keyword
		if (known == lowerKeyword)
		{
			// send back where it is in the list
			return i;
		}
	}

	// Orion doesn't know this keyword yet
	return -1;
}

// changes the reply for the response at a spot in the list
void Brain::UpdateReply(int index, const std::string& newReply)
{
	// make sure the spot is actually in the list before changing anything
	if (index < 0 || index >= GetCount())
	{
		// stop here since there's nothing at that spot
		return;
	}

	// change the reply on the response stored in the list, not a copy
	responses[index].SetReply(newReply);
}

// turns one response into a line for the save file
std::string Brain::MakeLine(const Response& response) const
{
	// put the keyword and reply on one line with a | between them
	return response.GetKeyword() + "|" + response.GetReply();
}

// saves everything Orion knows to his brain file
void Brain::Save() const
{
	// open the brain file to write to, which replaces what was in it before
	std::ofstream file(fileName);

	// check if the file didn't open
	if (!file.is_open())
	{
		// let the user know Orion couldn't save
		std::cout << "Orion: I couldn't save my brain to " << fileName << ".\n";

		// stop here since there's no file to write to
		return;
	}

	// go through every response Orion knows
	for (const Response& response : responses)
	{
		// write the response as one line
		file << MakeLine(response) << "\n";
	}

	// close the file now that we're done
	file.close();
}

// loads everything Orion knows from his brain file, and gives back true if he loaded anything
bool Brain::Load()
{
	// open the brain file to read from
	std::ifstream file(fileName);

	// check if the file didn't open, like the first time Orion ever runs
	if (!file.is_open())
	{
		// nothing was loaded
		return false;
	}

	// holds one line from the file
	std::string line;

	// read the file one line at a time
	while (std::getline(file, line))
	{
		// find where the | is that splits the keyword and reply
		size_t bar = line.find('|');

		// check if the line doesn't have a |
		if (bar == std::string::npos)
		{
			// skip lines that aren't saved responses
			continue;
		}

		// teach Orion the keyword before the | and the reply after it
		AddResponse(line.substr(0, bar), line.substr(bar + 1));
	}

	// close the file now that we're done
	file.close();

	// send back true if Orion knows anything now
	return GetCount() > 0;
}
