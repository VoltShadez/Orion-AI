#pragma once
#include <string>
#include <vector>
#include "Topic.h"

// the everyday conversation Orion already knows before anyone teaches him anything
class SmallTalk
{
private:
	// every topic Orion knows how to talk about
	std::vector<Topic> topics;

	// how sentences start that Orion can answer using the user's own words, like "i like"
	std::vector<std::string> patternStarts;

	// the casual reply for each sentence start, where {} gets swapped for the rest of the sentence
	std::vector<std::string> patternCasual;

	// the normal reply for each sentence start, where {} gets swapped for the rest of the sentence
	std::vector<std::string> patternNormal;

	// words people often say first before what they really mean, like "ugh" or "bruh"
	std::vector<std::string> fillerWords;

	// words that start a reason, like "cuz", so Orion only repeats the main part back
	std::vector<std::string> reasonWords;

public:
	// fills in all the topics Orion knows
	SmallTalk();

	// finds the topic that best fits the message, or gives back nullptr if none fit
	const Topic* FindTopic(const std::string& message) const;

	// gives back a reply that reuses the user's own words if the message starts with a pattern Orion knows, or an empty string if it doesn't
	std::string PatternReply(const std::string& message, bool casual) const;
};
