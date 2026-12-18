#include <iostream>
#include <cctype>
#include <cstring>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <ctime>
#include "ChatBot.h"
#include "Input.h"

// makes a ChatBot that uses the brain, user and profiles passed in
ChatBot::ChatBot(Brain* newBrain, User* newUser, Profiles* newProfiles)
	// store the pointers to the brain, user and profiles
	: brain(newBrain), user(newUser), profiles(newProfiles)
{
	// first casual backup reply that keeps the conversation going
	casualDefaults.push_back("I feel you. Tell me more about that.");

	// second casual backup reply that keeps the conversation going
	casualDefaults.push_back("Ahh okay, I hear you. What else is good?");

	// third casual backup reply that keeps the conversation going
	casualDefaults.push_back("That's what's up. What else is going on?");

	// fourth casual backup reply that keeps the conversation going
	casualDefaults.push_back("Facts. What made you think of that?");

	// fifth casual backup reply that keeps the conversation going
	casualDefaults.push_back("Bet, keep going, I'm listening.");

	// first normal backup reply that keeps the conversation going
	normalDefaults.push_back("I see. Tell me more about that.");

	// second normal backup reply that keeps the conversation going
	normalDefaults.push_back("I hear you. What else is going on with you?");

	// third normal backup reply that keeps the conversation going
	normalDefaults.push_back("Got it. What else is on your mind?");

	// fourth normal backup reply that keeps the conversation going
	normalDefaults.push_back("That makes sense. How do you feel about it?");

	// first casual reply to a question Orion can't answer
	casualQuestionDefaults.push_back("Ooh good question. I don't know that one yet, but say look up and I'll search it.");

	// second casual reply to a question Orion can't answer
	casualQuestionDefaults.push_back("Hmm, not sure fr. What do you think?");

	// first normal reply to a question Orion can't answer
	normalQuestionDefaults.push_back("That's a good question! I'm not sure yet, but say look up and I'll search it for you.");

	// second normal reply to a question Orion can't answer
	normalQuestionDefaults.push_back("Hmm, I'm not sure. What do you think?");

	// words that mean the user is asking Orion what their name is
	myNameWords = { "whats my name", "what's my name", "who am i", "do you know my name", "remember my name" };

	// words that count as saying hi
	helloWords = { "hello", "hi", "hey", "yo", "sup", "wassup", "howdy", "gm", "good morning", "yerr", "whats good" };

	// words that count as saying bye
	byeWords = { "bye", "goodbye", "peace", "cya", "see ya", "see you later", "talk later", "gotta go", "gtg", "good night", "goodnight", "ttyl", "im out" };

	// words people add after a goodbye, like "bye bro"
	byeEndings = { "orion", "bro", "man", "dawg", "fam", "homie", "yall", "lol" };

	// slang words that mean the user is talking casual
	slangWords = { "yo", "bro", "bruh", "sup", "wassup", "wsg", "wsp", "wyd", "ngl", "fr", "lol", "lmao", "lmaooo", "dawg", "homie", "fam", "bet", "nah", "gonna", "tryna", "finna", "lowkey", "highkey", "deadass", "hbu", "wbu", "idk", "tbh", "aight", "ight", "aint", "u", "ur", "whats good", "no cap", "bussin", "mid", "sus", "ong", "on god", "slay", "smh", "istg", "fs", "rn", "goat", "sheesh", "tweakin", "cooked", "rizz", "yall", "yerr", "hmu", "lmk", "imma", "gotta", "wanna", "kinda", "shit", "damn", "hell", "af", "tf", "wtf", "ion", "nun", "lemme" };

	// words that mean the user is asking for the time or date
	timeWords = { "what time", "the time", "time is it", "what day", "the date", "todays date", "today's date" };

	// ways the user can start a message to have Orion look something up
	// words a question usually starts with
	questionStarts = { "how", "what", "whats", "who", "whos", "where", "wheres", "why", "when", "which", "can", "could", "do", "does", "did", "are", "is", "will", "would", "should", "have", "has" };

	// ways the user can start a message to have Orion look something up
	lookUpStarts = { "look up", "search up", "search for", "search", "google", "can you look up", "can you search", "can you google", "orion look up", "please look up" };
}

// gives back a random backup reply that matches how the user is talking, using question replies if the message was a question
std::string ChatBot::GetDefaultReply(const std::string& message, bool casual) const
{
	// check if the user asked a question with a question mark
	bool question = message.find('?') != std::string::npos;

	// get the message in lowercase with no apostrophes
	std::string simple = Simplify(message);

	// grab the first word of the message
	std::string firstWord = simple.substr(0, simple.find(' '));

	// go through each word a question can start with
	for (const std::string& start : questionStarts)
	{
		// check if the message starts with that word
		if (firstWord == start)
		{
			// count it as a question even without a question mark
			question = true;
		}
	}

	// check if it's a casual question
	if (question && casual)
	{
		// send back a random casual question reply
		return casualQuestionDefaults[rand() % static_cast<int>(casualQuestionDefaults.size())];
	}

	// check if it's a normal question
	if (question)
	{
		// send back a random normal question reply
		return normalQuestionDefaults[rand() % static_cast<int>(normalQuestionDefaults.size())];
	}

	// check if the user is talking casual
	if (casual)
	{
		// send back a random casual backup reply
		return casualDefaults[rand() % static_cast<int>(casualDefaults.size())];
	}

	// send back a random normal backup reply
	return normalDefaults[rand() % static_cast<int>(normalDefaults.size())];
}

// checks if any word from the list shows up in the message as its own word
bool ChatBot::SaysAny(const std::vector<std::string>& words, const std::string& message) const
{
	// go through every word in the list
	for (const std::string& word : words)
	{
		// make a Response with the word so we can use its whole-word check
		Response check(word, "");

		// check if the word is in the message
		if (check.Matches(message))
		{
			// found one, so the user said it
			return true;
		}
	}

	// none of the words were in the message
	return false;
}

// splits a long line into shorter pieces so it doesn't wrap around the console window
std::vector<std::string> ChatBot::WrapLine(const std::string& line, int width) const
{
	// holds the pieces of the line
	std::vector<std::string> pieces;

	// holds the piece being built right now
	std::string current;

	// holds the word being read right now
	std::string word;

	// go through every character in the line, plus one extra spot to finish the last word
	for (int i = 0; i <= (int)line.size(); i++)
	{
		// check if this is a space or the end of the line, which means a word just ended
		if (i == (int)line.size() || line[i] == ' ')
		{
			// check if adding this word would make the piece too long
			if (!current.empty() && (int)(current.size() + 1 + word.size()) > width)
			{
				// save the piece since it's full
				pieces.push_back(current);

				// start a new piece
				current.clear();
			}

			// check if the piece already has words in it
			if (!current.empty())
			{
				// put a space before the next word
				current += " ";
			}

			// add the word to the piece
			current += word;

			// start reading a new word
			word.clear();
		}
		else
		{
			// add this character to the word
			word += line[i];
		}
	}

	// save the last piece
	pieces.push_back(current);

	// send back all the pieces
	return pieces;
}

// draws Orion as a stick figure with his line next to him, and draws over the old one if redraw is true
void ChatBot::DrawOrion(const std::string& head, const std::string& arms, const std::string& line, bool redraw) const
{
	// split Orion's line so each piece fits next to him without wrapping
	std::vector<std::string> pieces = WrapLine(line, 60);

	// count how many lines get drawn, the head line plus one for each piece, but never less than 3 so his legs fit
	int rows = (int)pieces.size() + 1;

	// check if there are fewer than 3 lines
	if (rows < 3)
	{
		// use 3 so his head, body and legs all get drawn
		rows = 3;
	}

	// check if Orion is already on the screen
	if (redraw)
	{
		// move the cursor back up to the top of the old drawing so the new pose draws over it
		std::cout << "\x1b[" << rows << "A";
	}

	// draw his head
	std::cout << "\r " << head << "   \n";

	// go through each line under his head
	for (int row = 1; row < rows; row++)
	{
		// check if this is the body line
		if (row == 1)
		{
			// draw his arms and body
			std::cout << "\r " << arms << "   ";
		}
		// check if this is the legs line
		else if (row == 2)
		{
			// draw his legs
			std::cout << "\r / \\   ";
		}
		else
		{
			// leave space where his body would be
			std::cout << "\r       ";
		}

		// check if there's a piece of his line for this row
		if (row - 1 < (int)pieces.size())
		{
			// check if this is the first piece
			if (row == 1)
			{
				// print the first piece, which starts with Orion:
				std::cout << pieces[row - 1];
			}
			else
			{
				// line up the rest under the words after Orion:
				std::cout << "       " << pieces[row - 1];
			}
		}

		// go to the next line
		std::cout << "\n";
	}

	// show everything right away
	std::cout << std::flush;
}

// shows Orion's line with him waving next to it
void ChatBot::Wave(const std::string& line) const
{
	// draw Orion standing normal
	DrawOrion(" o ", "/|\\", line, false);

	// wave 3 times
	for (int i = 0; i < 3; i++)
	{
		// wait a quarter of a second so you can see it
		std::this_thread::sleep_for(std::chrono::milliseconds(250));

		// redraw Orion with his hand up
		DrawOrion(" o/", "/| ", line, true);

		// wait a quarter of a second so you can see it
		std::this_thread::sleep_for(std::chrono::milliseconds(250));

		// redraw Orion with his hand back down
		DrawOrion(" o ", "/|\\", line, true);
	}
}

// shows Orion's line with him blinking next to it
void ChatBot::Blink(const std::string& line) const
{
	// draw Orion standing normal
	DrawOrion(" o ", "/|\\", line, false);

	// wait half a second before he blinks
	std::this_thread::sleep_for(std::chrono::milliseconds(500));

	// redraw Orion with his eyes closed
	DrawOrion(" - ", "/|\\", line, true);

	// keep his eyes closed for a moment
	std::this_thread::sleep_for(std::chrono::milliseconds(150));

	// redraw Orion with his eyes open again
	DrawOrion(" o ", "/|\\", line, true);
}

// checks if the user typed exit, no matter how they capitalized it or if they added spaces or punctuation
bool ChatBot::IsExit(const std::string& message) const
{
	// compare the cleaned up message to exit
	return CleanMessage(message) == "exit";
}

// gives back the message in lowercase with no apostrophes and no spaces or punctuation on the ends
std::string ChatBot::CleanMessage(const std::string& message) const
{
	// get the message in lowercase with no apostrophes
	std::string clean = Simplify(message);

	// keep taking off the last character while it isn't a letter or number
	while (!clean.empty() && !std::isalnum((unsigned char)clean[clean.size() - 1]))
	{
		// take off the last character
		clean.pop_back();
	}

	// keep taking off the first character while it isn't a letter or number
	while (!clean.empty() && !std::isalnum((unsigned char)clean[0]))
	{
		// take off the first character
		clean.erase(0, 1);
	}

	// give back the cleaned up message
	return clean;
}

// checks if the whole message is just a goodbye, like "bye" or "gtg orion"
bool ChatBot::IsGoodbye(const std::string& message) const
{
	// get the message cleaned up
	std::string clean = CleanMessage(message);

	// go through every word people add after a goodbye
	for (const std::string& ending : byeEndings)
	{
		// check if the message is long enough to end with a space and this word
		if (clean.size() > ending.size() + 1)
		{
			// check if the message ends with a space and this word
			if (clean.substr(clean.size() - ending.size() - 1) == " " + ending)
			{
				// take the word off the end so only the goodbye is left
				clean = clean.substr(0, clean.size() - ending.size() - 1);
			}
		}
	}

	// go through every goodbye word
	for (const std::string& bye : byeWords)
	{
		// check if the whole message is this goodbye
		if (clean == bye)
		{
			// the user is saying goodbye
			return true;
		}
	}

	// the message is more than just a goodbye
	return false;
}

// gives back the time and date in a reply that matches how the user is talking
std::string ChatBot::TimeReply(bool casual) const
{
	// get the current time
	std::time_t now = std::time(nullptr);

	// holds the time split into hours, minutes, day and so on
	std::tm parts{};

	// fill in the parts using the computer's local time
	localtime_s(&parts, &now);

	// holds the time written out as text
	char text[64];

	// write the time like 04:45 PM on Wednesday, December
	std::strftime(text, sizeof(text), "%I:%M %p on %A, %B", &parts);

	// turn the time into a string and add the day of the month, like 7 instead of 07
	std::string written = std::string(text) + " " + std::to_string(parts.tm_mday);

	// check if the hour starts with a 0, like 04:45
	if (written[0] == '0')
	{
		// take the 0 off so it reads 4:45
		written.erase(0, 1);
	}

	// check if the user is talking casual
	if (casual)
	{
		// send back a casual answer
		return "It's " + written + " rn.";
	}

	// send back a normal answer
	return "It's " + written + ".";
}

// opens a web search if the user asked Orion to look something up, and gives back true if he did
bool ChatBot::TryLookUp(const std::string& message, bool casual)
{
	// make a lowercase copy of the message
	std::string lower = ToLower(message);

	// holds what the user wants to look up
	std::string topic;

	// holds true once we find how the user asked
	bool asked = false;

	// go through every way the user can ask Orion to look something up
	for (const std::string& start : lookUpStarts)
	{
		// check if the message starts with this one
		if (lower.find(start + " ") == 0)
		{
			// grab everything after it as the topic
			topic = message.substr(start.size() + 1);

			// remember that the user asked
			asked = true;

			// stop looking
			break;
		}
	}

	// check if the user didn't ask Orion to look anything up
	if (!asked)
	{
		// Orion didn't look anything up
		return false;
	}

	// holds the topic written so it fits in a web address
	std::string search;

	// go through every character in the topic
	for (char letter : topic)
	{
		// check if it's a letter or number
		if (std::isalnum(static_cast<unsigned char>(letter)))
		{
			// keep it like it is
			search += letter;
		}
		// check if it's a space
		else if (letter == ' ')
		{
			// web addresses use + for spaces
			search += '+';
		}
	}

	// check if there was nothing left to search for
	if (search.empty())
	{
		// Orion didn't look anything up
		return false;
	}

	// holds what Orion says while he looks it up
	std::string line = casual ? "Orion: Bet, pulling up \"" + topic + "\" for you now." : "Orion: Sure, opening a search for \"" + topic + "\".";

	// show Orion saying it and blinking
	Blink(line);

	// save what Orion said to the history
	SaveToHistory(line);

	// open the search in the user's web browser
	std::system(("start \"\" \"https://www.google.com/search?q=" + search + "\"").c_str());

	// Orion looked it up
	return true;
}

// saves a line to the chat history
void ChatBot::SaveToHistory(const std::string& line)
{
	// add the line to the end of the history
	history.push_back(line);
}

// says hi to the user by name
void ChatBot::Greet() const
{
	// check if the main user has talked to Orion before
	if (user->IsMainUser() && !user->GetLastLogin().empty())
	{
		// welcome them back with their message count and when they last talked
		Wave("Orion: Welcome back " + user->GetName() + "! You've sent me " + std::to_string(user->GetMessageCount()) + " messages. Last time we talked was " + user->GetLastLogin() + ".");

		// stop here since they already got a greeting
		return;
	}

	// pick a random number from 0 to 2 for which greeting to use
	int pick = rand() % 3;

	// check if it's the first greeting
	if (pick == 0)
	{
		// first greeting
		Wave("Orion: Yo " + user->GetName() + ", what's good? I'm Orion.");
	}
	// check if it's the second greeting
	else if (pick == 1)
	{
		// second greeting
		Wave("Orion: Hey " + user->GetName() + "! Orion here, what's up?");
	}
	else
	{
		// third greeting
		Wave("Orion: What's up " + user->GetName() + ", I'm Orion. Let's talk.");
	}
}

// says bye to the user by name
void ChatBot::SayBye() const
{
	// pick a random number from 0 to 2 for which goodbye to use
	int pick = rand() % 3;

	// check if it's the first goodbye
	if (pick == 0)
	{
		// first goodbye
		Wave("Orion: Aight, later " + user->GetName() + "!");
	}
	// check if it's the second goodbye
	else if (pick == 1)
	{
		// second goodbye
		Wave("Orion: Peace out " + user->GetName() + ", hit me up anytime.");
	}
	else
	{
		// third goodbye
		Wave("Orion: Catch you later " + user->GetName() + "!");
	}
}

// chats with the user until they type exit
void ChatBot::Chat()
{
	// tell the user how to get back to the menu
	std::cout << "\nYou're chatting with Orion. Type anything to talk, or type exit or bye to go back to the menu.\n\n";

	// holds whatever the user types
	std::string message;

	// keep chatting until the user types exit
	while (true)
	{
		// show a prompt with the user's name
		std::cout << user->GetName() << ": ";

		// read the whole line the user typed, and check if the input closed
		if (!std::getline(std::cin, message))
		{
			// move to a new line so the next text doesn't print on the prompt
			std::cout << "\n";

			// leave the chat loop since there's nothing left to read
			break;
		}

		// check if the user wants to go back to the menu
		if (IsExit(message))
		{
			// leave the chat loop
			break;
		}

		// count this message for the user's profile
		user->AddMessage();

		// save the user's profile right away so closing the window doesn't lose the count
		SaveProfile();

		// save what the user said to the history
		SaveToHistory(user->GetName() + ": " + message);

		// check if the user is talking casual so Orion can match them
		bool casual = SaysAny(slangWords, message);

		// check if the user wants to teach Orion something, but not if they're asking Orion to teach them
		if (SaysAny({ "teach" }, message) && !SaysAny({ "teach me" }, message))
		{
			// let the user know Orion is ready to learn
			std::cout << (casual ? "Orion: Bet, teach me something.\n" : "Orion: Sure, I'm ready to learn.\n");

			// start teaching Orion
			Teach();

			// wait for the next message
			continue;
		}

		// check if the user asked Orion to look something up
		if (TryLookUp(message, casual))
		{
			// wait for the next message
			continue;
		}

		// holds what Orion will say back
		std::string reply;

		// look for something the user taught Orion that matches the message
		const Response* match = brain->FindMatch(message);

		// look for a sentence pattern Orion can answer with the user's own words
		std::string patternReply = smallTalk.PatternReply(message, casual);

		// look for an everyday topic that matches the message
		const Topic* topic = smallTalk.FindTopic(message);

		// check if the user taught Orion something for this
		if (match != nullptr)
		{
			// use what the user taught him
			reply = match->GetReply();
		}
		// check if the user is asking for the time or date
		else if (SaysAny(timeWords, message))
		{
			// tell them the time and date
			reply = TimeReply(casual);
		}
		// check if the user is asking Orion what their name is
		else if (SaysAny(myNameWords, message))
		{
			// tell them their name
			reply = casual ? "You're " + user->GetName() + ", duh lol." : "You're " + user->GetName() + "!";
		}
		// check if Orion can answer using the user's own words
		else if (!patternReply.empty())
		{
			// use the filled-in pattern reply
			reply = patternReply;
		}
		// check if Orion knows how to talk about this
		else if (topic != nullptr)
		{
			// use a reply from that topic that matches how the user talks
			reply = topic->GetReply(casual);
		}
		else
		{
			// use a backup reply that matches how the user talks
			reply = GetDefaultReply(message, casual);
		}

		// put together what Orion says
		std::string line = "Orion: " + reply;

		// check if the user said hi or bye
		if (SaysAny(helloWords, message) || SaysAny(byeWords, message))
		{
			// say it with Orion waving
			Wave(line);
		}
		else
		{
			// say it with Orion blinking
			Blink(line);
		}

		// save what Orion said to the history
		SaveToHistory(line);

		// check if the user's whole message was just a goodbye
		if (IsGoodbye(message))
		{
			// let the user know they're heading back to the menu
			std::cout << "\n(Back to the menu)\n";

			// leave the chat loop
			break;
		}
	}
}

// lets the user teach Orion a new keyword and reply
void ChatBot::Teach()
{
	// holds the keyword the user wants to teach
	std::string keyword;

	// holds the reply that goes with the keyword
	std::string reply;

	// ask for the keyword
	std::cout << "\nType the word or phrase Orion should listen for: ";

	// read the keyword, and check if the input closed
	if (!std::getline(std::cin, keyword))
	{
		// move to a new line so the next text doesn't print on the prompt
		std::cout << "\n";

		// stop here without teaching anything
		return;
	}

	// ask for the reply
	std::cout << "Type what Orion should say back: ";

	// read the reply, and check if the input closed
	if (!std::getline(std::cin, reply))
	{
		// move to a new line so the next text doesn't print on the prompt
		std::cout << "\n";

		// stop here without teaching anything
		return;
	}

	// take the spaces off the start and end of the keyword
	keyword = Trim(keyword);

	// take the spaces off the start and end of the reply
	reply = Trim(reply);

	// make sure neither one was left empty or was only spaces
	if (keyword.empty() || reply.empty())
	{
		// let the user know nothing was saved
		std::cout << "Orion: I need both a word and a reply to learn something.\n";

		// stop here without teaching anything
		return;
	}

	// make sure the keyword doesn't have a | since that splits the keyword and reply in the brain file
	if (keyword.find('|') != std::string::npos)
	{
		// let the user know nothing was saved
		std::cout << "Orion: The word I listen for can't have a | in it. Try it without one.\n";

		// stop here without teaching anything
		return;
	}

	// check if Orion already knows this keyword
	int spot = brain->FindKeyword(keyword);

	// check if Orion found it in his brain
	if (spot != -1)
	{
		// show what Orion says now and ask if the user wants to change it
		std::cout << "Orion: I already know \"" << brain->GetResponse(spot).GetKeyword() << "\". Right now I say \"" << brain->GetResponse(spot).GetReply() << "\". Want me to say your new reply instead? Type y for yes or n for no: ";

		// check if the user said yes
		if (GetYesNo())
		{
			// swap the old reply for the new one
			brain->UpdateReply(spot, reply);

			// save Orion's brain so the new reply sticks
			brain->Save();

			// let the user know Orion updated it
			std::cout << "Orion: Got you. Now I'll say \"" << reply << "\".\n";
		}
		else
		{
			// let the user know nothing changed
			std::cout << "Orion: Cool, I'll keep it how it was.\n";
		}

		// stop here so Orion doesn't learn the same keyword twice
		return;
	}

	// add the new keyword and reply to Orion's brain
	brain->AddResponse(keyword, reply);

	// save Orion's brain so he remembers it next time
	brain->Save();

	// let the user know Orion learned it
	std::cout << "Orion: Bet! Now I know what to say to \"" << keyword << "\".\n";
}

// prints every keyword and reply Orion knows
void ChatBot::ShowKnowledge() const
{
	// print a title
	std::cout << "\n===== WHAT ORION KNOWS =====\n";

	// check if Orion doesn't know anything yet
	if (brain->GetCount() == 0)
	{
		// let the user know Orion's brain is empty
		std::cout << "Orion doesn't know anything yet. Teach him from the menu!\n";

		// stop here since there's nothing to print
		return;
	}

	// go through every response in the brain
	for (int i = 0; i < brain->GetCount(); ++i)
	{
		// print a number, then the keyword and the reply that goes with it
		std::cout << i + 1 << ". " << brain->GetResponse(i).GetKeyword() << " -> " << brain->GetResponse(i).GetReply() << "\n";
	}

	// show the total at the bottom
	std::cout << "Total: " << brain->GetCount() << "\n";
}

// prints the user's name and message count
void ChatBot::ShowProfile() const
{
	// print a title
	std::cout << "\n===== YOUR PROFILE =====\n";

	// print the user's name
	std::cout << "Name: " << user->GetName() << "\n";

	// print how many messages they've sent
	std::cout << "Messages sent: " << user->GetMessageCount() << "\n";

	// print when they last talked to Orion, if they have a profile
	if (user->IsMainUser())
	{
		// print the last login
		std::cout << "Last login: " << user->GetLastLogin() << "\n";
	}

	// print whether they have a saved profile
	std::cout << "Saved profile: " << (user->IsMainUser() ? "Yes" : "No, just visiting") << "\n";
}

// prints everything said during the chat and asks if the user wants to clear it
void ChatBot::ShowHistory()
{
	// print a title
	std::cout << "\n===== CHAT HISTORY =====\n";

	// check if nothing has been said yet
	if (history.empty())
	{
		// let the user know the history is empty
		std::cout << "No messages yet. Pick 1 from the menu to start chatting with Orion!\n";

		// stop here since there's nothing to print
		return;
	}

	// go through every line in the history
	for (size_t i = 0; i < history.size(); ++i)
	{
		// print the line
		std::cout << history[i] << "\n";
	}

	// show how many lines are in the history
	std::cout << "Total lines: " << history.size() << "\n";

	// ask if the user wants to clear the history
	std::cout << "\nDo you want to clear the chat history? Type y for yes or n for no: ";

	// check if the user said yes
	if (GetYesNo())
	{
		// remove every line from the history
		history.clear();

		// let the user know the history was cleared
		std::cout << "Orion: Chat history cleared.\n";
	}
}

// lets the user pick something for Orion to forget
void ChatBot::Forget()
{
	// show everything Orion knows with numbers next to them
	ShowKnowledge();

	// check if there's nothing to forget
	if (brain->GetCount() == 0)
	{
		// stop here since there's nothing to remove
		return;
	}

	// ask which one to forget
	std::cout << "\nType the number Orion should forget, or 0 to cancel: ";

	// get a number between 0 and how many responses Orion knows
	int pick = GetNumber(0, brain->GetCount());

	// check if the user changed their mind
	if (pick == 0)
	{
		// let the user know nothing was removed
		std::cout << "Orion: Okay, I'll keep everything.\n";

		// stop here without removing anything
		return;
	}

	// remember the keyword before it gets removed so we can show it
	std::string keyword = brain->GetResponse(pick - 1).GetKeyword();

	// remove the response the user picked, and subtract 1 since the list starts at 0
	brain->RemoveResponse(pick - 1);

	// save Orion's brain so he stays forgotten next time
	brain->Save();

	// let the user know Orion forgot it
	std::cout << "Orion: Done, I forgot \"" << keyword << "\". Like it never happened.\n";
}

// saves that the user just logged in, if they have a profile
void ChatBot::LogIn()
{
	// check if the user has a saved profile
	if (user->IsMainUser())
	{
		// save the time they logged in
		user->SetLastLogin(GetNow());

		// save their profile
		SaveProfile();
	}
}

// saves the user's profile, if they have one
void ChatBot::SaveProfile()
{
	// check if the user has a saved profile
	if (user->IsMainUser())
	{
		// put the user's newest info into the profiles
		profiles->Update(*user);

		// save every profile to the file
		profiles->Save();
	}
}

// asks for a name and switches to a brand new profile
void ChatBot::NewProfile()
{
	// print a title
	std::cout << "\n===== NEW PROFILE =====\n";

	// ask for the new person's name
	std::string name = AskName();

	// check if the user didn't type a name
	if (name == "Friend")
	{
		// let them know a profile needs a real name
		std::cout << "Orion: A profile needs a name, so I didn't make one.\n";

		// stop here
		return;
	}

	// look for a profile that already has this name
	int spot = profiles->Find(name);

	// check if a profile with this name is already saved
	if (spot != -1)
	{
		// let them know to load it instead
		std::cout << "Orion: I already have a profile for " << profiles->GetUser(spot).GetName() << ". Pick 8 to load it.\n";

		// stop here
		return;
	}

	// save the current user before switching
	SaveProfile();

	// start a brand new user
	*user = User();

	// set their name
	user->SetName(name);

	// mark them as a saved profile
	user->SetMainUser(true);

	// say hi to the new person
	Greet();

	// save that they just logged in
	LogIn();
}

// shows the saved profiles and switches to the one the user picks
void ChatBot::LoadProfile()
{
	// print a title
	std::cout << "\n===== SAVED PROFILES =====\n";

	// check if there are no saved profiles
	if (profiles->GetCount() == 0)
	{
		// let them know there's nothing to load
		std::cout << "No saved profiles yet. Pick 7 to make one!\n";

		// stop here
		return;
	}

	// go through every saved profile
	for (int i = 0; i < profiles->GetCount(); i++)
	{
		// get the profile at this spot
		const User& saved = profiles->GetUser(i);

		// show its number, name and when they last talked
		std::cout << (i + 1) << ". " << saved.GetName() << " (last time we talked: " << saved.GetLastLogin() << ")\n";
	}

	// ask which one to load
	std::cout << "Type the number of the profile to load, or 0 to cancel: ";

	// get a valid number
	int pick = GetNumber(0, profiles->GetCount());

	// check if they canceled
	if (pick == 0)
	{
		// let them know nothing changed
		std::cout << "Orion: No problem, nothing changed.\n";

		// stop here
		return;
	}

	// check if they picked the profile that's already loaded
	if (user->IsMainUser() && profiles->Find(user->GetName()) == pick - 1)
	{
		// let them know they're already on it
		std::cout << "Orion: You're already on " << user->GetName() << "'s profile.\n";

		// stop here
		return;
	}

	// save the current user before switching
	SaveProfile();

	// switch to the picked profile
	*user = profiles->GetUser(pick - 1);

	// make sure it's marked as a saved profile
	user->SetMainUser(true);

	// say welcome back to them
	Greet();

	// save that they just logged in
	LogIn();
}
