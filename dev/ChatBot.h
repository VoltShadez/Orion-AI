#pragma once
#include <string>
#include <vector>
#include "Brain.h"
#include "User.h"
#include "Profiles.h"
#include "SmallTalk.h"

// runs the conversation and connects the Brain and the User
class ChatBot
{
private:
	// points to Orion's brain so the ChatBot can use what it knows
	Brain* brain;

	// points to the user so the ChatBot can greet them and count messages
	User* user;

	// points to every saved profile so the ChatBot can save the user and switch to someone else
	Profiles* profiles;

	// the everyday conversation Orion already knows
	SmallTalk smallTalk;

	// every line said during the chat, in order
	std::vector<std::string> history;

	// backup replies Orion uses when he doesn't know an answer and the user is talking casual
	std::vector<std::string> casualDefaults;

	// backup replies Orion uses when he doesn't know an answer and the user is talking normal
	std::vector<std::string> normalDefaults;

	// backup replies Orion uses when the user asks a question he can't answer and is talking casual
	std::vector<std::string> casualQuestionDefaults;

	// backup replies Orion uses when the user asks a question he can't answer and is talking normal
	std::vector<std::string> normalQuestionDefaults;

	// words that mean the user is asking Orion what their name is
	std::vector<std::string> myNameWords;

	// words that count as saying hi to Orion
	std::vector<std::string> helloWords;

	// words that count as saying bye to Orion
	std::vector<std::string> byeWords;

	// slang words that mean the user is talking casual
	std::vector<std::string> slangWords;

	// words that mean the user is asking for the time or date
	std::vector<std::string> timeWords;

	// ways the user can start a message to have Orion look something up
	std::vector<std::string> lookUpStarts;

	// words a question usually starts with, for when the user doesn't type a question mark
	std::vector<std::string> questionStarts;

	// names and words people add after a goodbye, like "bye bro"
	std::vector<std::string> byeEndings;

	// gives back a random backup reply that matches how the user is talking, using question replies if the message was a question
	std::string GetDefaultReply(const std::string& message, bool casual) const;

	// checks if the user typed exit, no matter how they capitalized it
	bool IsExit(const std::string& message) const;

	// gives back the message in lowercase with no apostrophes and no spaces or punctuation on the ends
	std::string CleanMessage(const std::string& message) const;

	// checks if the whole message is just a goodbye, like "bye" or "gtg orion"
	bool IsGoodbye(const std::string& message) const;

	// saves a line to the chat history
	void SaveToHistory(const std::string& line);

	// checks if any word from the list shows up in the message as its own word
	bool SaysAny(const std::vector<std::string>& words, const std::string& message) const;

	// gives back the time and date in a reply that matches how the user is talking
	std::string TimeReply(bool casual) const;

	// opens a web search if the user asked Orion to look something up, and gives back true if he did
	bool TryLookUp(const std::string& message, bool casual);

	// draws Orion as a stick figure with his line next to him, moving the cursor up first if he's being redrawn
	void DrawOrion(const std::string& head, const std::string& arms, const std::string& line, bool redraw) const;

	// splits a long line into shorter pieces so it doesn't wrap around the console window
	std::vector<std::string> WrapLine(const std::string& line, int width) const;

	// shows Orion's line with him waving next to it
	void Wave(const std::string& line) const;

	// shows Orion's line with him blinking next to it
	void Blink(const std::string& line) const;

public:
	// makes a ChatBot that uses the brain and user passed in
	ChatBot(Brain* newBrain, User* newUser, Profiles* newProfiles);

	// says hi to the user by name
	void Greet() const;

	// says bye to the user by name
	void SayBye() const;

	// chats with the user until they type exit
	void Chat();

	// lets the user teach Orion a new keyword and reply
	void Teach();

	// prints every keyword and reply Orion knows
	void ShowKnowledge() const;

	// prints the user's name and message count
	void ShowProfile() const;

	// prints everything said during the chat and asks if the user wants to clear it
	void ShowHistory();

	// lets the user pick something for Orion to forget
	void Forget();

	// saves that the user just logged in, if they have a profile
	void LogIn();

	// saves the user's profile, if they have one
	void SaveProfile();

	// asks for a name and switches to a brand new profile
	void NewProfile();

	// shows the saved profiles and switches to the one the user picks
	void LoadProfile();
};
