#include "Brain.h"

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
