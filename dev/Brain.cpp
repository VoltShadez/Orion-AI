#include "Brain.h"
#include <cctype>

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

	// grab the response at that spot
	Response response = responses[index];

	// give it the new reply
	response.SetReply(newReply);
}
