#include "Response.h"
#include <cctype>

// stores the keyword and reply when a new Response is made
Response::Response(const std::string& newKeyword, const std::string& newReply)
// copy the values passed in into the class variables
	: keyword(newKeyword), reply(newReply)
{
}

// gives back the keyword
std::string Response::GetKeyword() const
{
	// send the stored keyword back
	return keyword;
}

// gives back the reply
std::string Response::GetReply() const
{
	// send the stored reply back
	return reply;
}

// changes the reply to a new one
void Response::SetReply(const std::string& newReply)
{
	// replace the old reply with the new one
	reply = newReply;
}

// checks if the keyword shows up in the user's message as its own word, no matter if it uses capital letters
bool Response::Matches(const std::string& message) const
{
	// make a copy of the message so it can be changed to lowercase
	std::string lowerMessage = message;

	// go through every letter in the message copy
	for (char& letter : lowerMessage)
	{
		// change the letter to lowercase
		letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
	}

	// make a copy of the keyword so it can be changed to lowercase
	std::string lowerKeyword = keyword;

	// go through every letter in the keyword copy
	for (char& letter : lowerKeyword)
	{
		// change the letter to lowercase
		letter = static_cast<char>(std::tolower(static_cast<unsigned char>(letter)));
	}

	// find the first spot where the keyword shows up in the message
	size_t spot = lowerMessage.find(lowerKeyword);

	// keep checking every spot the keyword shows up
	while (spot != std::string::npos)
	{
		// find the spot right after the keyword ends
		size_t end = spot + lowerKeyword.size();

		// check if there's a letter right before the keyword
		bool letterBefore = spot > 0 && std::isalpha(static_cast<unsigned char>(lowerMessage[spot - 1]));

		// check if there's a letter right after the keyword
		bool letterAfter = end < lowerMessage.size() && std::isalpha(static_cast<unsigned char>(lowerMessage[end]));

		// check if the keyword is its own word here
		if (!letterBefore && !letterAfter)
		{
			// the keyword is its own word, so it's a match
			return true;
		}

		// look for the keyword again after this spot
		spot = lowerMessage.find(lowerKeyword, spot + 1);
	}

	// the keyword never showed up as its own word, so it's not a match
	return false;
}
