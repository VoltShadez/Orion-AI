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

	// find where the keyword shows up in the message
	size_t spot = lowerMessage.find(lowerKeyword);

	// check if the keyword isn't in the message at all
	if (spot == std::string::npos)
	{
		// the keyword isn't there, so it's not a match
		return false;
	}

	// check if there's a letter right before the keyword, which means it's part of a bigger word
	if (spot > 0 && std::isalpha(static_cast<unsigned char>(lowerMessage[spot - 1])))
	{
		// the keyword is inside a bigger word, so it doesn't count
		return false;
	}

	// the keyword is its own word, so it's a match
	return true;
}
