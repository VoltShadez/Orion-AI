#pragma once
#include <string>
#include <vector>
#include "Response.h"

// holds everything Orion knows and finds the right reply
class Brain
{
private:
	// every keyword and reply Orion knows
	std::vector<Response> responses;

	// the file Orion saves what he knows to
	std::string fileName = "brain.txt";

	// turns one response into a line for the save file
	std::string MakeLine(const Response& response) const;

public:
	// teaches Orion a new keyword and reply
	void AddResponse(const std::string& keyword, const std::string& reply);

	// finds a response that matches the message, or gives back nullptr if nothing matches
	const Response* FindMatch(const std::string& message) const;

	// gives back how many responses Orion knows
	int GetCount() const;

	// gives back the response at a spot in the list
	const Response& GetResponse(int index) const;

	// removes the response at a spot in the list
	void RemoveResponse(int index);

	// gives back the spot of a keyword Orion already knows, or -1 if he doesn't know it
	int FindKeyword(const std::string& keyword) const;

	// changes the reply for the response at a spot in the list
	void UpdateReply(int index, const std::string& newReply);

	// saves everything Orion knows to his brain file
	void Save() const;

	// loads everything Orion knows from his brain file, and gives back true if he loaded anything
	bool Load();
};
