#include <cstdlib>
#include "Topic.h"
#include "Response.h"

// stores the keywords and replies when a new Topic is made
Topic::Topic(const std::vector<std::string>& newKeywords, const std::vector<std::string>& newCasualReplies, const std::vector<std::string>& newNormalReplies)
	// copy the lists passed in into the class variables
	: keywords(newKeywords), casualReplies(newCasualReplies), normalReplies(newNormalReplies)
{
}

// gives back how long the longest matching keyword is, or 0 if none of them are in the message
int Topic::MatchLength(const std::string& message) const
{
	// holds the length of the longest keyword found so far
	int longest = 0;

	// go through every keyword for this topic
	for (const std::string& keyword : keywords)
	{
		// make a Response with the keyword so we can use its whole-word check
		Response check(keyword, "");

		// check if the keyword is in the message and longer than the last one we found
		if (check.Matches(message) && static_cast<int>(keyword.size()) > longest)
		{
			// remember this keyword's length
			longest = static_cast<int>(keyword.size());
		}
	}

	// send back the longest match, or 0 if nothing matched
	return longest;
}

// gives back a random reply that matches how the user is talking
std::string Topic::GetReply(bool casual) const
{
	// check if the user is talking casual
	if (casual)
	{
		// send back a random casual reply
		return casualReplies[rand() % static_cast<int>(casualReplies.size())];
	}

	// send back a random normal reply
	return normalReplies[rand() % static_cast<int>(normalReplies.size())];
}
