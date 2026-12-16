#pragma once
#include <string>
#include <vector>

// one thing Orion knows how to talk about, with the words that bring it up and the ways he answers
class Topic
{
private:
	// the words or phrases that bring up this topic
	std::vector<std::string> keywords;

	// what Orion says when the user is talking casual
	std::vector<std::string> casualReplies;

	// what Orion says when the user is talking normal
	std::vector<std::string> normalReplies;

public:
	// makes a Topic with its keywords and both kinds of replies
	Topic(const std::vector<std::string>& newKeywords, const std::vector<std::string>& newCasualReplies, const std::vector<std::string>& newNormalReplies);

	// gives back how long the longest matching keyword is, or 0 if none of them are in the message
	int MatchLength(const std::string& message) const;

	// gives back a random reply that matches how the user is talking
	std::string GetReply(bool casual) const;
};
