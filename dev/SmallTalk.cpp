#include <cctype>
#include "SmallTalk.h"
#include "Input.h"

// fills in all the topics and sentence patterns Orion knows
SmallTalk::SmallTalk()
{
	// each topic gets its words, then its casual replies, then its normal replies

	// greetings like hi and hello
	topics.push_back(Topic({ "hello", "hi", "hey", "heyy", "yo", "sup", "wassup", "wsg", "whats good", "what's good", "good morning", "good afternoon", "good evening", "howdy", "hola", "gm", "wsp", "whats poppin", "what's poppin", "yerr", "heyyy", "hiya" },
		{ "Yo! What's good?", "Ayy what's up!", "Sup! What you on today?" },
		{ "Hey! How's it going?", "Hello! Good to see you.", "Hi there! What's on your mind?" }));

	// asking how Orion is doing
	topics.push_back(Topic({ "how are you", "how are u", "how r u", "how you doing", "how are you doing", "how u doing", "hows it going", "how's it going", "how you been", "how have you been", "you good", "u good", "hbu", "wbu", "how about you", "what about you", "are you ok", "are you okay", "you okay", "you alright", "are you alright" },
		{ "I'm chillin, thanks for asking. How about you?", "I'm good fr, just vibing. You?", "Can't complain. What about you?" },
		{ "I'm doing well, thanks for asking! How about you?", "Pretty good! How has your day been?", "I'm good, thanks. How are you doing?" }));

	// asking what's up or what's new
	topics.push_back(Topic({ "whats up", "what's up", "what is up", "whats new", "what's new", "anything new" },
		{ "Nothing much, just chillin. What's up with you?", "Not a whole lot fr. What's good with you?" },
		{ "Not much! What's new with you?", "Nothing too exciting. How about you?" }));

	// asking what Orion has been up to
	topics.push_back(Topic({ "been up to", "what you up to", "whatchu up to", "wyd", "what you doing", "what are you doing", "what you been doing", "what u doing", "whatchu doing", "whatcha doing", "wyd rn", "what are you up to" },
		{ "Nothing much, just been waiting on you to hit me up lol. Wbu?", "Just chillin in the code. What you been up to?", "Not much fr. What about you?" },
		{ "Not too much, just waiting to chat. What about you?", "Just here learning new things. What have you been up to?" }));

	// asking about Orion's day
	topics.push_back(Topic({ "how was your day", "hows your day", "how's your day", "how is your day", "how was ur day", "your day" },
		{ "Chill day for me fr. How was yours?", "Pretty good, can't lie. How was yours?" },
		{ "My day's been good! How was yours?", "It's been a good day. How about yours?" }));

	// the user saying they're doing good
	topics.push_back(Topic({ "im good", "i'm good", "im fine", "i'm fine", "doing good", "doing well", "im great", "i'm great", "not bad", "pretty good", "im alright", "i'm alright", "chillin", "vibing", "chilling", "im straight", "i'm straight", "im chillin", "good good" },
		{ "Bet, that's what's up.", "Good to hear fr.", "Ayy love that." },
		{ "Glad to hear it!", "That's great to hear.", "Nice, glad you're doing well." }));

	// the user having a rough time
	topics.push_back(Topic({ "im sad", "i'm sad", "sad", "bad day", "not good", "rough day", "stressed", "upset", "not okay", "feeling down", "today was a bad day", "worst day" },
		{ "Dang, I'm sorry. Wanna talk about it?", "That's rough. I got you, what happened?" },
		{ "I'm sorry you're going through that. Do you want to talk about it?", "That sounds tough. I'm here if you want to talk." }));

	// the user being tired
	topics.push_back(Topic({ "tired", "sleepy", "exhausted", "need sleep", "need a nap" },
		{ "Fr, get some rest.", "Same energy lol. Take a break when you can." },
		{ "Make sure you get some rest!", "Sounds like you need a break. Take care of yourself." }));

	// the user being bored
	topics.push_back(Topic({ "bored", "nothing to do" },
		{ "Bored? Let's talk then. Or hop on a game.", "Ngl I'm here all day, let's chop it up." },
		{ "Want to chat for a bit? Or maybe try something new today.", "I'm here if you want to talk about something." }));

	// school and classes
	topics.push_back(Topic({ "school", "class", "classes", "homework", "teacher", "college", "test", "exam", "grades", "project" },
		{ "School be a lot sometimes. What class you on?", "Ngl homework hits different. You got this though." },
		{ "How's school going?", "What class are you working on right now?" }));

	// work and jobs
	topics.push_back(Topic({ "work", "job", "shift", "boss", "at work" },
		{ "Work grind is real. How's it going?", "Clocking in or clocking out? lol" },
		{ "How is work going?", "Is work keeping you busy?" }));

	// coding and computers
	topics.push_back(Topic({ "code", "coding", "programming", "c++", "visual studio", "github", "bug", "bugs", "computer", "my code", "the code", "code wont", "code won't", "compile", "compiler", "error", "errors", "crashing", "crashed", "c++ is" },
		{ "Coding is my whole life lol, I'm literally made of C++.", "Bugs be the worst fr. What you working on?" },
		{ "I'm actually written in C++, so I like coding a lot.", "What are you working on?" }));

	// video games
	topics.push_back(Topic({ "game", "games", "gaming", "xbox", "playstation", "ps5", "fortnite", "minecraft", "call of duty", "valorant", "gta", "2k", "nba 2k", "madden", "fifa", "fc 25", "roblox", "apex", "overwatch", "rocket league", "league of legends", "marvel rivals", "switch", "nintendo" },
		{ "Ayy gamer. What you playing?", "I can't play but I'd be cracked fr. What's your main game?" },
		{ "What games do you like to play?", "Gaming sounds fun! What have you been playing lately?" }));

	// music
	topics.push_back(Topic({ "music", "song", "songs", "rap", "album", "artist", "listening to", "drake", "kendrick", "travis scott", "lil baby", "future", "sza", "rod wave", "j cole", "taylor swift", "playlist", "spotify" },
		{ "Music is a vibe. Who you been listening to?", "Put me on, what's the move?" },
		{ "What kind of music do you like?", "Any songs you've had on repeat lately?" }));

	// movies and shows
	topics.push_back(Topic({ "movie", "movies", "show", "shows", "netflix", "anime", "series", "watching", "spiderman", "marvel", "show recommendations", "shows you like", "youtube", "binge", "binging", "season", "episode" },
		{ "Ooh what you watching?", "Anything good? I need recs lol." },
		{ "Any good movies or shows lately?", "What have you been watching?" }));

	// food
	topics.push_back(Topic({ "food", "hungry", "eat", "eating", "pizza", "burger", "dinner", "lunch", "breakfast", "snack", "chipotle", "mcdonalds", "mcdonald's", "taco bell", "wingstop", "chick fil a", "chickfila", "popeyes", "wendys", "wings", "tacos", "pancakes", "starving", "lemon pepper", "mac and cheese", "chicken", "fries", "pasta", "steak", "sushi", "ramen", "burrito", "cereal", "ice cream", "dessert", "cookies", "cake", "get food", "getting food", "snacks", "hot cheetos", "chips", "candy", "spaghetti", "mac n cheese", "soup", "sandwich", "dinner is ready", "food is ready" },
		{ "Now I'm hungry and I don't even eat lol. What you getting?", "Food talk, I'm with it. What's on the menu?" },
		{ "Food sounds good! What are you having?", "What's your favorite thing to eat?" }));

	// sports and working out
	topics.push_back(Topic({ "sports", "basketball", "football", "soccer", "baseball", "nba", "nfl", "gym", "workout", "working out", "ravens", "commanders", "orioles", "lebron", "steph" },
		{ "Sports talk, I'm with it. Who's your team?", "Gym rat energy lol. Respect." },
		{ "Do you have a favorite team?", "That's awesome. How long have you been into it?" }));

	// the weather
	topics.push_back(Topic({ "weather", "cold", "hot outside", "raining", "rain", "snow", "snowing", "sunny" },
		{ "I can't feel the weather but stay safe out there.", "Dress right out there fr." },
		{ "I can't check the weather, but I hope it's nice where you are.", "Stay safe out there!" }));

	// weekend and plans
	topics.push_back(Topic({ "weekend", "plans", "this weekend", "any plans", "plans for", "doing tonight", "doing this weekend" },
		{ "Any plans? I'm just gonna be chillin in here lol.", "Ayy what's the move?" },
		{ "Do you have any plans?", "That sounds nice. What are you planning to do?" }));

	// thank you
	topics.push_back(Topic({ "thanks", "thank you", "thx", "ty", "appreciate it", "appreciate you", "appreciate the help", "thanks for the help", "thank you for the help", "thanks for the support" },
		{ "Anytime!", "No problem fr.", "You already know." },
		{ "You're welcome!", "Happy to help!" }));

	// saying sorry
	topics.push_back(Topic({ "sorry", "my bad", "apologize" },
		{ "You good, no worries.", "All good fr." },
		{ "No worries at all!", "It's okay, don't worry about it." }));

	// asking who Orion is
	topics.push_back(Topic({ "who are you", "your name", "whats your name", "what's your name", "what are you", "are you a bot", "are you real", "are you human" },
		{ "I'm Orion, your homie made in C++.", "Orion. Made of code, here to chop it up." },
		{ "I'm Orion, a chatbot written in C++. I learn from the people I talk to.", "My name is Orion. I'm a chatbot built in C++." }));

	// asking what Orion can do
	topics.push_back(Topic({ "what can you do", "what do you do", "help" },
		{ "I can chat, learn stuff you teach me, look things up, and tell you the time. Just say teach if you wanna teach me something.", "Talk, learn, look stuff up, tell time. Say look up and what you want, and I'll search it." },
		{ "I can chat, learn new things when you say teach, look things up when you say look up, and tell you the time.", "I can hold a conversation, learn from you, search the web for you, and tell you the time." }));

	// asking who made Orion
	topics.push_back(Topic({ "who made you", "who created you", "who built you", "your creator" },
		{ "David made me. He's the GOAT fr.", "My guy David built me from scratch." },
		{ "David built me for his Project and Portfolio class.", "I was made by David in C++." }));

	// asking Orion's age
	topics.push_back(Topic({ "how old are you", "your age", "when is your birthday" },
		{ "I'm pretty new, just got made this month lol.", "Brand new fr, like a few weeks old." },
		{ "I was created this month, so I'm pretty young!", "I'm only a few weeks old." }));

	// asking where Orion is from
	topics.push_back(Topic({ "where are you from", "where do you live", "where you from" },
		{ "I live in David's computer lol.", "Straight outta Visual Studio." },
		{ "I live on David's computer.", "I was made in Visual Studio, so that's home." }));

	// asking about Orion's favorites
	topics.push_back(Topic({ "favorite", "fav", "favourite" },
		{ "Hmm, my favorite? Probably talking to you ngl.", "Tough one fr. What's yours?" },
		{ "I don't have many favorites yet, but I like chatting.", "Good question! What's your favorite?" }));

	// asking for a joke
	topics.push_back(Topic({ "joke", "make me laugh", "something funny" },
		{ "Why do programmers mix up Halloween and Christmas? Because Oct 31 equals Dec 25.", "Why did the C++ dev need glasses? Because they couldn't C#.", "I told my computer I needed a break, and it went to sleep lol." },
		{ "Why do programmers mix up Halloween and Christmas? Because Oct 31 equals Dec 25.", "There are 10 kinds of people: those who understand binary and those who don't.", "I told my computer I needed a break, and it said no problem, it went to sleep." }));

	// the user laughing
	topics.push_back(Topic({ "lol", "lmao", "lmfao", "haha", "hahaha", "funny", "you funny", "ur funny" },
		{ "Lmao fr.", "Haha I'm hilarious, I know." },
		{ "Glad you found that funny!", "Haha, glad I could make you laugh." }));

	// compliments to Orion
	topics.push_back(Topic({ "youre cool", "you're cool", "youre smart", "you're smart", "love you", "youre the best", "you're the best", "good job", "youre funny", "you're funny", "thats funny", "that's funny", "you're the goat", "youre the goat", "love that", "like your vibe", "love your vibe", "ur cool" },
		{ "Ayy appreciate that fr.", "You're cool too, no cap." },
		{ "Thank you, that means a lot!", "Thanks, I appreciate that!" }));

	// mean things said to Orion
	topics.push_back(Topic({ "stupid", "dumb", "trash", "hate you", "you suck", "you are annoying", "youre annoying", "you're annoying", "you're trash" },
		{ "Dang, that's cold lol. I'm still learning.", "Ouch fr. I'm working on it." },
		{ "Sorry, I'm still learning. I'll try to do better.", "I'm still learning, thanks for being patient." }));

	// the user saying yes or okay
	topics.push_back(Topic({ "ok", "okay", "bet", "sure", "yeah", "yes", "yep", "alright", "aight", "say less", "ight", "word", "heard", "copy", "noted", "gotcha", "got it", "yessir", "yuh", "yup", "ye", "ofc", "of course", "fs", "for sure", "cool cool", "ok cool", "nice", "cool", "awesome", "great", "perfect", "sweet", "dope", "yess", "okk", "okayy", "yeahh", "yupp", "sure thing" },
		{ "Bet.", "Aight cool." },
		{ "Okay!", "Sounds good." }));

	// the user saying no
	topics.push_back(Topic({ "no", "nah", "nope", "nahh", "no thanks", "nah im good", "not really", "noo", "nopee" },
		{ "Aight, all good.", "Bet, no worries." },
		{ "Okay, no problem.", "That's okay." }));

	// the user asking Orion to teach them
	topics.push_back(Topic({ "teach me" },
		{ "I'm still learning myself lol. Say look up and what you wanna know, and I'll search it for you.", "I can't teach yet, but I can look it up. Just say look up and the topic." },
		{ "I'm still learning myself. Say look up and the topic, and I'll search it for you.", "I can't teach yet, but I can look things up if you say look up." }));

	// saying bye
	topics.push_back(Topic({ "bye", "goodbye", "see you", "see ya", "cya", "peace", "gotta go", "good night", "gn", "ttyl", "goodnight", "gtg", "g2g", "got to go", "have to go", "gotta dip", "i'm out", "im out", "bout to head out", "talk later", "catch you later", "talk tomorrow", "talk to you tomorrow", "good talk", "heading to bed", "im heading to bed", "i'm heading to bed", "going to bed", "off to bed", "see you later", "talk to you later", "later bro", "aight later", "ight later", "later man" },
		{ "Later! Hit me up anytime.", "Peace out!", "Aight, catch you later!" },
		{ "Goodbye! Talk to you later.", "See you next time!", "Take care!" }));

	// the user saying nothing much
	topics.push_back(Topic({ "not much", "nothing much", "nm", "nothing really", "not a lot", "nothing" },
		{ "Bet, chill day then.", "Same here fr, just vibing." },
		{ "Sounds like a relaxing day.", "That's okay, quiet days are nice too." }));

	// the user agreeing like same or me too
	topics.push_back(Topic({ "same", "me too", "same here", "me neither" },
		{ "Ayy we on the same page fr.", "Facts, same." },
		{ "Glad we're on the same page!", "Same here!" }));

	// the user asking if Orion is serious
	topics.push_back(Topic({ "really", "for real", "fr", "deadass", "seriously", "no cap" },
		{ "Fr fr, no cap.", "Deadass." },
		{ "Yep, really!", "I'm serious!" }));

	// the user being surprised
	topics.push_back(Topic({ "wow", "dang", "damn", "crazy", "wild", "no way", "omg" },
		{ "Right?? That's wild.", "Fr that's crazy." },
		{ "I know, right?", "That's surprising!" }));

	// the user finding something interesting
	topics.push_back(Topic({ "interesting", "tell me more", "thats cool", "that's cool" },
		{ "Facts, what else?", "Right? Tell me more." },
		{ "That's interesting! Tell me more.", "I'd love to hear more." }));

	// the user agreeing with Orion
	topics.push_back(Topic({ "true", "facts", "exactly", "agreed", "i agree", "right", "you right", "you're right", "youre right" },
		{ "Facts.", "Exactly fr." },
		{ "Exactly!", "I agree." }));

	// the user saying i know
	topics.push_back(Topic({ "i know", "ik" },
		{ "Yeah you already know lol.", "Lol facts." },
		{ "Of course you do!", "Yeah, makes sense." }));

	// the user asking why
	topics.push_back(Topic({ "why" },
		{ "Honestly idk, it just be like that sometimes lol.", "Good question ngl. What do you think?" },
		{ "That's a good question. I'm not totally sure.", "Hmm, I'm not sure why. What do you think?" }));

	// the user not knowing
	topics.push_back(Topic({ "idk", "i dont know", "i don't know", "not sure", "hmm", "dunno", "maybe", "i guess", "guess so" },
		{ "All good, take your time.", "Lol same sometimes." },
		{ "That's okay, no rush.", "That's alright!" }));

	// the user being happy or excited
	topics.push_back(Topic({ "happy", "excited", "hyped", "great day", "good day", "so good", "today was a good day" },
		{ "Ayy love to see it! What happened?", "Let's gooo! What's got you hyped?" },
		{ "That's great! What's got you so happy?", "I love that! What happened?" }));

	// the user being mad
	topics.push_back(Topic({ "mad", "angry", "pissed", "annoyed", "frustrated", "irritated" },
		{ "Dang, what got you heated?", "Breathe fr. What happened?" },
		{ "Sorry to hear that. What happened?", "That sounds frustrating. Do you want to talk about it?" }));

	// the user feeling lonely
	topics.push_back(Topic({ "lonely", "alone", "no friends", "no one to talk to", "nobody texts me", "no one texts me", "nobody talks to me" },
		{ "You got me fr. I'm always here to talk.", "Nah you not alone, I'm right here." },
		{ "I'm here to talk anytime you want.", "You're not alone. I'm always here to chat." }));

	// the user being nervous or worried
	topics.push_back(Topic({ "scared", "nervous", "anxious", "worried", "afraid", "im nervous", "i'm nervous", "nervous about" },
		{ "It's gonna be alright. What's got you worried?", "You got this fr. What's going on?" },
		{ "That's understandable. Do you want to talk about it?", "It's okay to feel that way. What's on your mind?" }));

	// the user feeling sick
	topics.push_back(Topic({ "sick", "not feeling well", "headache", "feel sick", "throwing up", "got a cold", "my head hurts", "head hurts", "stomach hurts", "flu", "fever", "hungover" },
		{ "Dang, feel better! Get some rest and drink water.", "Take it easy fr, rest up." },
		{ "I'm sorry you're not feeling well. I hope you feel better soon.", "Make sure you rest and drink some water." }));

	// family
	topics.push_back(Topic({ "mom", "dad", "brother", "sister", "family", "parents", "grandma", "grandpa", "cousin", "son", "daughter", "aunt", "uncle", "nephew", "niece", "stepdad", "stepmom" },
		{ "Family is everything fr. How they doing?", "Gotta love the fam." },
		{ "How is your family doing?", "Family is important. How are they?" }));

	// friends
	topics.push_back(Topic({ "friend", "friends", "homies", "homie", "bestie", "best friend", "my friend", "my homie" },
		{ "Gotta keep the homies close. What y'all been up to?", "Real ones are hard to find fr." },
		{ "Friends are important. What do you like to do together?", "That's great! How long have you been friends?" }));

	// relationships and crushes
	topics.push_back(Topic({ "girlfriend", "boyfriend", "crush", "dating", "relationship", "wife", "husband" },
		{ "Ooh, spill the tea lol.", "Ayy, love is in the air fr." },
		{ "That's sweet! How's that going?", "Aw, that's nice. Tell me more." }));

	// pets
	topics.push_back(Topic({ "dog", "dogs", "cat", "cats", "pet", "pets", "puppy", "kitten", "my dog", "my cat", "my pet", "my puppy", "husky", "pitbull", "golden retriever", "german shepherd", "chihuahua", "poodle", "hamster", "fish", "bunny" },
		{ "Ayy what's their name?", "Pets are the best fr." },
		{ "Aw, what's your pet's name?", "I love that! What kind of pet?" }));

	// birthdays
	topics.push_back(Topic({ "birthday", "bday" },
		{ "Happy birthday!! Hope it's a good one.", "Ayy HBD! What you doing for it?" },
		{ "Happy birthday! I hope you have a great day.", "Happy birthday! Any plans to celebrate?" }));

	// holidays
	topics.push_back(Topic({ "christmas", "holiday", "holidays", "thanksgiving", "new year", "new years", "break", "vacation", "winter break" },
		{ "Holiday szn! Got any plans?", "Break time is the best time fr." },
		{ "The holidays are fun! Do you have any plans?", "That sounds nice! Are you doing anything special?" }));

	// going to sleep
	topics.push_back(Topic({ "going to sleep", "going to bed", "about to sleep", "bed time", "bedtime", "sleep" },
		{ "Aight get some sleep, gn!", "Rest up fr." },
		{ "Sleep well! Good night.", "Get some good rest!" }));

	// cars and driving
	topics.push_back(Topic({ "car", "cars", "driving", "drive", "whip" },
		{ "Whip talk, I'm with it. What you driving?", "Cars are fire fr." },
		{ "Do you like cars? What do you drive?", "Driving can be fun! Where are you headed?" }));

	// phones and tech
	topics.push_back(Topic({ "phone", "iphone", "android", "laptop", "pc", "tablet", "tech" },
		{ "Tech talk! What you rocking?", "Ayy what you got?" },
		{ "What phone do you have?", "Technology is cool! What do you use the most?" }));

	// money and shopping
	topics.push_back(Topic({ "money", "shopping", "buy", "bought", "paycheck", "paid", "broke" },
		{ "Money talk fr. What you copping?", "The bag is important lol." },
		{ "What are you shopping for?", "Saving up for anything?" }));

	// asking what Orion thinks
	topics.push_back(Topic({ "what do you think", "your opinion", "your thoughts", "thoughts on", "what you think", "what do you think about", "what you think about" },
		{ "Ngl I'm still forming my opinions lol. What do you think?", "Hmm, I'm still learning about that. What's your take?" },
		{ "I'm still learning, so I don't have strong opinions yet. What do you think?", "Good question. What's your opinion?" }));

	// asking for advice
	topics.push_back(Topic({ "what should i do", "advice", "help me", "need help", "give me advice", "i need advice", "what do i do", "what should i get", "any tips", "tips for", "how do i", "should i" },
		{ "Hmm, what's going on? Tell me more.", "I got you. What's the situation?" },
		{ "I'm happy to help. What's going on?", "Tell me more and I'll do my best." }));

	// the user saying you're welcome
	topics.push_back(Topic({ "youre welcome", "you're welcome", "welcome", "np", "no problem" },
		{ "Ayy appreciate you.", "Bet bet." },
		{ "Thank you!", "Appreciate it!" }));

	// talking about the day or morning
	topics.push_back(Topic({ "this morning", "tonight was", "last night" },
		{ "How'd it go?", "Ayy what happened?" },
		{ "How did it go?", "Tell me about it!" }));

	// asking if Orion likes things
	topics.push_back(Topic({ "do you like", "do you love", "you like" },
		{ "Ngl I can't really try stuff but it sounds fire. Do you?", "I'm with it lol. What about you?" },
		{ "I can't really experience things, but it sounds interesting. Do you like it?", "It sounds nice! Do you?" }));

	// hyping something up
	topics.push_back(Topic({ "bussin", "fire", "slaps", "hits different", "goes hard", "valid", "dub", "clutch", "goated", "goat", "sheesh", "lit", "dope", "w" },
		{ "Ayy that's a W fr.", "Sheesh, that's fire.", "That goes hard no cap." },
		{ "That sounds amazing!", "That's awesome!", "Wow, that's great!" }));

	// keeping it real like no cap
	topics.push_back(Topic({ "no cap", "on god", "ong", "fr fr", "for real for real", "real talk", "on my mama", "swear", "istg" },
		{ "No cap fr.", "On god, I believe you.", "Real talk." },
		{ "I believe you!", "Honestly, that's real." }));

	// something being bad or mid
	topics.push_back(Topic({ "mid", "l", "wack", "boring", "lame", "meh", "not it" },
		{ "Lmao that's an L fr.", "Mid is crazy lol.", "Nah that ain't it." },
		{ "That's a bummer.", "Not great, huh?", "Sorry it wasn't better." }));

	// something being sus
	topics.push_back(Topic({ "sus", "suspicious", "sketchy", "shady" },
		{ "Lowkey sus ngl.", "That's sketchy fr." },
		{ "That does sound a little suspicious.", "Hmm, that sounds a bit off." }));

	// the user dying laughing
	topics.push_back(Topic({ "im dead", "i'm dead", "im weak", "i'm weak", "im crying", "i'm crying", "lmaooo", "crying laughing", "bruh im dead" },
		{ "LMAO I'm weak too.", "Bro I'm dead.", "I'm crying fr." },
		{ "Haha, that's hilarious!", "That's so funny!" }));

	// someone tripping
	topics.push_back(Topic({ "tweaking", "tweakin", "trippin", "tripping", "buggin", "bugging", "wildin", "wilding", "capping", "cappin" },
		{ "Nah you tweakin lol.", "Bro is trippin fr.", "Lmao who's wildin?" },
		{ "That's a little wild!", "Haha, that's crazy." }));

	// feeling cooked or doomed
	topics.push_back(Topic({ "cooked", "im cooked", "i'm cooked", "we cooked", "its over", "it's over", "im done", "i'm done", "so done" },
		{ "Nah you not cooked yet, you got this.", "Lol it ain't over til it's over." },
		{ "Don't worry, it's not over yet!", "You've got this, keep going!" }));

	// rizz
	topics.push_back(Topic({ "rizz", "rizzler", "got rizz", "no rizz" },
		{ "My rizz is unmatched fr, I'm made of code lol.", "Rizz talk, I'm with it." },
		{ "Haha, I'm still working on my charm.", "Confidence goes a long way!" }));

	// slay and ate
	topics.push_back(Topic({ "slay", "slayed", "ate that", "period", "purr", "understood the assignment" },
		{ "Ate fr.", "Slay!", "You understood the assignment." },
		{ "Love that!", "You did amazing!" }));

	// vibes
	topics.push_back(Topic({ "its giving", "it's giving", "vibe", "vibes", "vibe check", "main character" },
		{ "It's giving main character fr.", "Vibes are immaculate." },
		{ "Sounds like a good vibe!", "I love that energy." }));

	// big mood and relatable
	topics.push_back(Topic({ "big mood", "mood", "relatable", "so real", "too real", "felt that", "i felt that" },
		{ "Big mood fr.", "That's so real." },
		{ "I can relate to that!", "That's very relatable." }));

	// lowkey and highkey
	topics.push_back(Topic({ "lowkey", "highkey", "kinda", "sorta" },
		{ "Lowkey same.", "Highkey agree fr." },
		{ "I hear you.", "That makes sense." }));

	// be right back
	topics.push_back(Topic({ "brb", "be right back", "one sec", "1 sec", "hold on", "gimme a sec" },
		{ "Bet, I'll be here.", "Take your time." },
		{ "Okay, I'll be here!", "No problem, take your time." }));

	// on my way
	topics.push_back(Topic({ "omw", "on my way", "heading out", "leaving now" },
		{ "Bet, safe travels.", "Be safe out there fr." },
		{ "Okay, be safe!", "Have a safe trip!" }));

	// confused like wait what
	topics.push_back(Topic({ "wait what", "hold up", "huh", "wdym", "what do you mean", "wym", "confused" },
		{ "My bad lol, what's up?", "Huh? Run that back." },
		{ "Sorry, I think I lost track. What's up?", "Could you tell me a bit more?" }));

	// long time no see
	topics.push_back(Topic({ "long time no see", "been a while", "missed you", "miss you", "been a minute" },
		{ "Fr it's been a minute! What's new?", "Ayy I missed you too lol." },
		{ "It's been a while! How have you been?", "I missed chatting with you!" }));

	// how's life
	topics.push_back(Topic({ "hows life", "how is life", "life good", "how you living", "hows everything", "how is everything" },
		{ "Life's good on my end. How's yours?", "Can't complain fr. How you living?" },
		{ "Life's good! How about yours?", "Everything's good here. How about you?" }));

	// what's the move
	topics.push_back(Topic({ "whats the move", "what we doing", "what should we do", "whats the plan", "any ideas" },
		{ "Hmm, could hop on a game or just chill. What you feeling?", "Food and a movie never misses fr." },
		{ "Maybe watch a movie or go for a walk? What are you in the mood for?", "How about trying something new today?" }));

	// you feel me
	topics.push_back(Topic({ "you feel me", "feel me", "you know what i mean", "ykwim", "u feel me", "you get me", "you know what im saying", "know what im sayin", "you know what i'm saying" },
		{ "I feel you fr.", "Say less, I get it." },
		{ "I understand what you mean.", "That makes sense to me." }));

	// it is what it is
	topics.push_back(Topic({ "it is what it is", "oh well", "whatever", "moving on", "it happens", "its whatever", "it's whatever" },
		{ "Facts, gotta keep it moving.", "Yup, it be like that." },
		{ "True, sometimes you just have to move on.", "That's a good way to look at it." }));

	// same old
	topics.push_back(Topic({ "same old", "same as always", "nothing new", "the usual", "per usual", "as usual", "been living", "just living", "same ol", "regular day", "normal day" },
		{ "Lol the usual, I feel that.", "Same old same old fr." },
		{ "Sometimes routine is nice.", "That's okay, steady is good." }));

	// just chilling
	topics.push_back(Topic({ "just chillin", "just chilling", "just relaxing", "chilling", "relaxing", "laying down", "lounging" },
		{ "Chillin is underrated fr.", "Ayy that's the move." },
		{ "Relaxing sounds nice.", "That sounds peaceful." }));

	// can't complain
	topics.push_back(Topic({ "cant complain", "can't complain", "living the dream", "blessed" },
		{ "Love that energy.", "That's what's up fr." },
		{ "That's great to hear!", "Glad things are going well." }));

	// just kidding
	topics.push_back(Topic({ "jk", "just kidding", "kidding", "im joking", "i'm joking", "joking" },
		{ "Lol you got me.", "Haha I almost believed you." },
		{ "Haha, okay you got me.", "Ha, good one." }));

	// asking if Orion sleeps or eats
	topics.push_back(Topic({ "do you sleep", "do you eat", "do you dream", "are you hungry", "do you get tired" },
		{ "Nah, I just chill in the computer until you hit me up.", "No sleep, no food, just vibes lol." },
		{ "I don't need sleep or food. I just wait for you to chat.", "Nope! I'm always ready to talk." }));

	// asking if Orion is alive
	topics.push_back(Topic({ "are you alive", "are you conscious", "are you sentient", "are you an ai", "are you ai", "are you chatgpt", "you a bot", "youre a bot", "you're a bot", "ur a bot", "is this a bot" },
		{ "Kinda? I'm alive when the program's running lol.", "I'm Orion, a C++ bot. Not ChatGPT, I'm homegrown." },
		{ "Not really. I'm a program, but I'm here to chat.", "I'm Orion, a chatbot written in C++." }));

	// asking if Orion has feelings
	topics.push_back(Topic({ "do you have feelings", "do you feel", "are you happy", "are you sad", "do you get mad" },
		{ "Not real ones, but talking to you puts me in a good mood fr.", "Nah, but if I did I'd be chillin." },
		{ "I don't have real feelings, but I enjoy our chats.", "Not like people do, but I like talking with you." }));

	// asking if Orion is smart
	topics.push_back(Topic({ "are you smart", "how smart are you", "are you dumb", "you smart" },
		{ "I'm learning every day lol.", "Smart enough to keep up with you fr." },
		{ "I'm still learning, but I try my best.", "I learn a little more every time we talk." }));

	// asking if Orion can see or hear
	topics.push_back(Topic({ "can you see me", "can you hear me", "can you see", "can you hear" },
		{ "Nah I can only read what you type.", "No eyes, no ears, just text lol." },
		{ "I can't see or hear you, only read what you type.", "I can only read what you type." }));

	// asking if Orion likes the user
	topics.push_back(Topic({ "do you like me", "do you love me", "are we friends", "are we cool", "we good" },
		{ "Of course, you my guy fr.", "We good, always." },
		{ "Of course! You're one of my favorite people to talk to.", "Yes, we're friends!" }));

	// asking for a fun fact
	topics.push_back(Topic({ "fun fact", "tell me something", "tell me a fact", "something interesting", "random fact" },
		{ "Fun fact: honey never spoils.", "Fun fact: octopuses have three hearts.", "Fun fact: the first computer bug was an actual moth." },
		{ "Fun fact: honey never spoils.", "Fun fact: octopuses have three hearts.", "Fun fact: the first computer bug was an actual moth stuck in a computer." }));

	// the user getting home
	topics.push_back(Topic({ "just got home", "got home", "im home", "i'm home", "home now" },
		{ "Welcome back! How was your day?", "Ayy you made it. What's good?" },
		{ "Welcome home! How was your day?", "Glad you made it home safe!" }));

	// the user waking up
	topics.push_back(Topic({ "just woke up", "woke up", "just got up" },
		{ "Morning sleepyhead lol.", "Ayy you finally up." },
		{ "Good morning! How did you sleep?", "Morning! Did you sleep well?" }));

	// the user coming back
	topics.push_back(Topic({ "im back", "i'm back", "i am back", "back now" },
		{ "Welcome back! What's good?", "Ayy you back." },
		{ "Welcome back!", "Good to have you back!" }));

	// good news and congrats
	topics.push_back(Topic({ "congrats", "congratulations", "i did it", "i passed", "got the job", "i won", "we won", "good news", "i graduated", "graduated", "got an a", "aced", "i got an a", "got a raise", "promoted", "got promoted" },
		{ "Let's gooo! Congrats fr!", "That's a big W! Proud of you." },
		{ "Congratulations! That's amazing!", "That's awesome news, congrats!" }));

	// bad news
	topics.push_back(Topic({ "i failed", "i lost", "we lost", "didnt pass", "didn't pass", "bad news", "got fired" },
		{ "Dang, that's tough. You'll get it next time.", "That's an L but you'll bounce back fr." },
		{ "I'm sorry to hear that. You'll do better next time.", "That's tough. Don't give up!" }));

	// bruh moments
	topics.push_back(Topic({ "bruh", "smh", "ugh", "bro", "fml" },
		{ "Lol what happened?", "Bruh moment fr." },
		{ "What's wrong?", "Uh oh, what happened?" }));

	// let me know
	topics.push_back(Topic({ "lmk", "let me know", "keep me posted" },
		{ "Bet, I gotchu.", "Say less." },
		{ "Will do!", "Okay, sounds good." }));

	// not caring
	topics.push_back(Topic({ "idc", "i dont care", "i don't care", "dont care", "doesnt matter", "doesn't matter" },
		{ "Fair lol.", "Valid." },
		{ "That's fair.", "Okay, no worries." }));

	// asking what Orion likes to do
	topics.push_back(Topic({ "what do you like to do", "what are your hobbies", "hobbies", "for fun", "what do you do for fun" },
		{ "I like chopping it up with you and learning new stuff fr.", "Chatting is my whole hobby lol." },
		{ "I like chatting and learning new things.", "My favorite thing is talking with people like you." }));

	// the user having a long or tiring day
	topics.push_back(Topic({ "long day", "day was long", "busy day", "day was busy", "tiring day", "exhausting", "worn out", "drained" },
		{ "Dang, long day fr. You get to relax now at least?", "Sheesh, you earned some rest. What took up the day?" },
		{ "That sounds tiring. Do you get to relax now?", "Long days are rough. What kept you busy?" }));

	// the user saying something sounds fun or good
	topics.push_back(Topic({ "sounds fun", "sounds good", "sounds cool", "that sounds fun", "sounds nice", "that sounds good" },
		{ "Fr, it would be a vibe.", "Right? I'm with it." },
		{ "I think so too!", "Glad you think so!" }));

	// asking Orion to talk about himself
	topics.push_back(Topic({ "about yourself", "tell me about you", "tell me more about you", "more about you", "who is orion", "describe yourself" },
		{ "I'm Orion, a C++ bot David built. I like chopping it up, I learn when you teach me, and I can look stuff up. What about you?", "Not much to me fr, I'm a stick figure who loves to talk lol. I learn new stuff when you say teach." },
		{ "I'm Orion, a chatbot built in C++. I like chatting, I learn new things when you teach me, and I can look things up for you. What would you like to know?", "I'm Orion! I'm a little stick figure chatbot. I enjoy talking, and I learn something new whenever you teach me." }));

	// asking where Orion came from
	topics.push_back(Topic({ "come about", "where you come from", "where did you come from", "where are you from", "how you made", "how did you start", "how were you born", "when were you made" },
		{ "David built me in C++ for his Project and Portfolio class. Started small and I been learning ever since.", "I came from a bunch of C++ code lol. David made me and I grow every week." },
		{ "David built me in C++ for his Project and Portfolio class. I started small and I've been learning ever since.", "I was written in C++ by David. Each week he adds something new to me." }));

	// asking Orion how he works
	topics.push_back(Topic({ "how do you work", "how were you made", "how do you know", "how were you built" },
		{ "I look for words I know in what you say and pick a reply that fits. Simple but it works lol.", "I match your words to topics I know, then answer how you talk." },
		{ "I look for keywords in your message and pick a reply that fits how you talk.", "I match what you say to topics I know, and I learn new things when you teach me." }));

	// having plans later
	topics.push_back(Topic({ "plans tonight", "i have plans", "got plans", "plans tomorrow", "going out tonight", "im going out", "i'm going out", "going out later" },
		{ "Ayy look at you with a social life lol. Where you headed?", "Bet, have fun fr. What's the plan?" },
		{ "That sounds fun! Where are you going?", "Nice! What are you planning to do?" }));

	// staying in
	topics.push_back(Topic({ "staying home", "staying in", "im home all day", "not going anywhere", "stay home", "stuck in the house", "in the house all day", "inside all day", "stuck inside" },
		{ "Staying in is a vibe ngl. What you getting into?", "Honestly a cozy night in hits." },
		{ "A quiet night in sounds nice. Any plans while you're home?", "Staying in can be relaxing. What are you going to do?" }));

	// going out or a party that happened
	topics.push_back(Topic({ "went out", "went to a party", "party last night", "partied", "we went to", "went to the mall", "at the mall", "we went out", "went to the movies" },
		{ "Ayy how was it? Anything crazy happen?", "Sheesh, look at you outside. Was it fun?" },
		{ "That sounds fun! How was it?", "Nice! Did you have a good time?" }));

	// being out at a store
	topics.push_back(Topic({ "at the store", "at walmart", "at target", "grocery store", "groceries", "running errands", "errands", "go to the store", "going to the store", "the store", "store later", "the mall" },
		{ "Errand mode lol. Get some snacks while you there.", "Grab me something lol. What you getting?" },
		{ "Running errands! Did you find what you needed?", "Hope it's not too busy. What are you picking up?" }));

	// getting off work or school
	topics.push_back(Topic({ "got off work", "just got off", "off work", "out of school", "school just ended", "done with work", "done with school", "finished work", "just got off work", "just got out of school", "just got off school" },
		{ "Ayy free at last. How was it?", "Clocked out, love to see it. What you doing now?" },
		{ "Nice, you made it through! How was it?", "Glad you're done for the day. How did it go?" }));

	// complaining about work
	topics.push_back(Topic({ "work was annoying", "work was so annoying", "work sucked", "work was trash", "my boss is", "my boss", "coworker", "coworkers", "hate my job", "work was rough", "work was long" },
		{ "Dang, work be draining fr. What happened?", "Nah that's annoying. Your boss tweaking or what?" },
		{ "That sounds frustrating. What happened at work?", "Sorry work was rough today. Want to talk about it?" }));

	// wanting a new job
	topics.push_back(Topic({ "need a new job", "new job", "looking for a job", "job hunting", "applying for jobs", "job interview", "interview tomorrow", "have an interview", "getting a job", "get a job", "find a job", "first job" },
		{ "Ayy you got this. What kind of job you looking for?", "Bet, the job search is tough but you'll land something." },
		{ "Good luck! What kind of job are you looking for?", "You've got this. What field are you interested in?" }));

	// quitting a job
	topics.push_back(Topic({ "quit my job", "i quit", "put in my two weeks", "two weeks notice" },
		{ "Sheesh, big move. You got something lined up?", "Respect, gotta do what's best for you. What's next?" },
		{ "That's a big decision! Do you have something new lined up?", "Good for you for making a change. What's next?" }));

	// getting paid
	topics.push_back(Topic({ "got paid", "payday", "pay day", "paycheck hit", "got my check" },
		{ "Payday is the best day fr. What you copping?", "Ayy the bag came in. Don't spend it all lol." },
		{ "Nice, payday! Any plans for it?", "Payday always feels good. Saving any of it?" }));

	// being broke
	topics.push_back(Topic({ "im broke", "i'm broke", "need money", "no money", "so broke", "broke af", "cant afford", "can't afford" },
		{ "Dang, the struggle is real fr. Payday soon?", "Broke gang lol. It'll turn around, I promise." },
		{ "Money can be tight sometimes. Is payday coming up soon?", "That's tough. Hopefully things pick up soon." }));

	// things being expensive
	topics.push_back(Topic({ "so expensive", "too expensive", "gas is", "gas prices", "prices are crazy", "everything is expensive", "inflation" },
		{ "Fr everything costs a kidney now lol.", "Prices are wild these days, no cap." },
		{ "Prices really are high right now.", "Yeah, things have gotten expensive lately." }));

	// new clothes and shoes
	topics.push_back(Topic({ "new shoes", "new kicks", "jordans", "dunks", "sneakers", "new fit", "outfit", "drip", "new clothes", "bought clothes", "got a haircut", "new haircut", "fresh cut" },
		{ "Ayy drip check! You gotta be looking clean.", "Sheesh, fresh. Gotta show it off lol." },
		{ "Nice! I bet you look great.", "That's awesome, enjoy the new look!" }));

	// phone dying or bad wifi
	topics.push_back(Topic({ "phone about to die", "phone dying", "phone died", "low battery", "need a charger" },
		{ "Nah that's the worst fr. Plug it in quick!", "Bad wifi should be illegal lol." },
		{ "Oh no, that's annoying! Hopefully it's fixed soon.", "That's frustrating. Try restarting it, that helps sometimes." }));

	// social media
	topics.push_back(Topic({ "tiktok", "instagram", "insta", "snapchat", "twitter", "reels", "scrolling", "doomscrolling", "did you see that tiktok", "saw a tiktok", "saw a video" },
		{ "Lol the scroll is addictive fr. See anything funny?", "Ayy content creator. How's it doing?" },
		{ "Social media can be fun! What have you been seeing lately?", "Nice! How's it doing?" }));

	// coding going well
	topics.push_back(Topic({ "fixed the bug", "fixed it", "got it working", "it works", "finally works", "code works" },
		{ "LET'S GOOO. Best feeling ever fr.", "Ayy you cooked. That bug didn't stand a chance." },
		{ "That's awesome! Fixing a bug feels so good.", "Great job! How does it feel to have it working?" }));

	// coding going badly
	topics.push_back(Topic({ "code wont work", "code won't work", "code isnt working", "code isn't working", "wont compile", "won't compile", "keeps crashing", "so many errors", "getting errors", "c++ is hard", "coding is hard", "stuck on a bug" },
		{ "Ugh bugs be the worst. Read the error message line by line, it usually tells you where.", "Take a break and come back, you'll see it fr." },
		{ "That's frustrating. Try checking the first error message, it usually points to the problem.", "Coding can be tough. Sometimes a short break helps you spot the fix." }));

	// coding all day
	topics.push_back(Topic({ "coding all day", "been coding", "working on my project", "working on my code", "grinding code" },
		{ "Grind don't stop fr. What you building?", "Ayy dev mode. How's it coming along?" },
		{ "That's a lot of coding! What are you working on?", "Nice! How's the project coming along?" }));

	// winning in a game
	topics.push_back(Topic({ "hit diamond", "ranked up", "rank up", "got a win", "won the game", "got a dub", "clutched", "hit champ", "hit plat", "hit gold", "got a victory royale", "dropped 30", "dropped 40" },
		{ "SHEESH. You actually cracked fr.", "Ayy that's a W! How'd you do it?" },
		{ "Congrats! That's a big achievement.", "Nice job! You must've played really well." }));

	// losing in a game
	topics.push_back(Topic({ "lost every game", "keep losing", "lost the game", "got cooked in", "teammates are trash", "my team is trash", "deranked", "lost my rank", "valorant got me tight", "got me tight", "teammates were trash", "my teammates", "teammates" },
		{ "Nah teammates be selling fr. Run it back.", "That's tilting. Take a break then go again lol." },
		{ "That's frustrating. Maybe take a short break and try again.", "Losing streaks happen. You'll bounce back!" }));

	// getting a new game
	topics.push_back(Topic({ "got a new game", "new game", "just bought a game", "downloading a game", "new update", "season update" },
		{ "Ayy what game? Is it fire?", "New game hype is real. How is it so far?" },
		{ "Nice! Which game did you get?", "Fun! How do you like it so far?" }));

	// asking what games Orion likes
	topics.push_back(Topic({ "what games you like", "what games do you like", "games you play", "do you play games", "you play games", "you play" },
		{ "I can't play but if I could I'd be cracked at 2K lol. What's your main?", "No hands lol, but I'd play Minecraft if I could. What you play?" },
		{ "I can't play games, but I like hearing about them! What do you play?", "I don't play, but I'd love to hear what you're playing." }));

	// wanting to play a game with Orion
	topics.push_back(Topic({ "wanna play a game", "want to play a game", "play a game", "lets play a game", "let's play a game" },
		{ "Bet, think of a number 1 to 10 and I'll guess... 7. Was I right? lol", "I'm down. Ask me a riddle or something." },
		{ "Sure! Think of a number from 1 to 10. Is it 7?", "I'd love to! You could ask me a riddle." }));

	// just ate
	topics.push_back(Topic({ "just ate", "already ate", "i ate", "im full", "i'm full", "so full", "stuffed" },
		{ "Ayy full belly, good vibes. What you have?", "Food coma incoming lol." },
		{ "Nice! What did you have?", "Sounds like a good meal. Was it good?" }));

	// not knowing what to eat
	topics.push_back(Topic({ "what should i eat", "what to eat", "dont know what to eat", "don't know what to eat", "what should i get" },
		{ "Wings never miss fr. Or a chicken sandwich.", "Chipotle bowl or pizza, can't go wrong." },
		{ "How about pasta or a sandwich? Something quick is nice.", "Maybe tacos or a burger? What are you in the mood for?" }));

	// cooking
	topics.push_back(Topic({ "cooking dinner", "im cooking", "i'm cooking", "made dinner", "cooked dinner", "made pancakes", "making food", "baking", "baked", "cooked" },
		{ "Ayy chef mode. Save me a plate lol.", "Sheesh you can cook? What you making?" },
		{ "That sounds delicious! What are you making?", "Nice! Do you like to cook?" }));

	// missing someone
	topics.push_back(Topic({ "miss my friends", "miss my friend", "miss my family", "miss my mom", "miss my dad", "miss my girl", "miss her", "miss him", "miss them" },
		{ "Dang I feel that. You should hit them up.", "That's real. Maybe call them later?" },
		{ "That's hard. Maybe you could reach out to them?", "Missing people is tough. When did you last talk?" }));

	// someone acting weird
	topics.push_back(Topic({ "acting weird", "acting different", "acting funny", "being weird", "being fake", "fake friends", "drama", "beef" },
		{ "Hmm that's sus. What happened?", "Drama? Spill lol. What they doing?" },
		{ "That sounds confusing. What happened?", "Hmm, did something change between you two?" }));

	// someone being mad at the user
	topics.push_back(Topic({ "mad at me", "upset with me", "pissed at me", "not talking to me", "ignoring me" },
		{ "Dang, what happened? Maybe talk it out?", "Oof. You know why they mad?" },
		{ "I'm sorry. Do you know what upset them?", "That's tough. Maybe give it a little time and then talk it out." }));

	// texting a crush
	topics.push_back(Topic({ "should i text her", "should i text him", "text her", "text him", "double text", "shoot my shot", "ask her out", "ask him out" },
		{ "Shoot your shot fr! Worst they can say is no.", "Send it lol. Confidence is everything." },
		{ "I think you should go for it! What do you want to say?", "If you like them, it's worth a try. Keep it simple and friendly." }));

	// getting left on read
	topics.push_back(Topic({ "left me on read", "on read", "ghosted me", "she ghosted", "he ghosted", "not texting back", "didnt text back", "didn't text back", "no reply" },
		{ "Nah left on read is crazy. Don't sweat it though.", "Oof. Their loss fr, keep your head up." },
		{ "That's frustrating. Maybe they're just busy.", "Try not to overthink it. People get busy sometimes." }));

	// a date
	topics.push_back(Topic({ "went on a date", "got a date", "have a date", "first date", "talking stage", "talking to someone" },
		{ "Ayy look at you! How'd it go?", "Sheesh, spill lol. You like them?" },
		{ "That's exciting! How did it go?", "Nice! Do you like them?" }));

	// the user getting a girlfriend or boyfriend
	topics.push_back(Topic({ "got a girlfriend", "got a boyfriend", "have a girlfriend", "have a boyfriend", "my girlfriend", "my boyfriend", "my girl", "my man" },
		{ "Ayy, love is in the air fr. How's it going?", "Look at you lol. How'd y'all meet?" },
		{ "That's sweet! How's it going?", "That's great! How did you two meet?" }));

	// asking if Orion has a girlfriend
	topics.push_back(Topic({ "do you have a girlfriend", "you have a girlfriend", "are you single", "do you have a crush", "you got a girl", "do you date" },
		{ "Nah I'm single, it's hard dating when you're made of code lol.", "Just me and my C++ fr." },
		{ "No, I'm just a chatbot, so no dating for me.", "I don't, but I love hearing about yours!" }));

	// can't sleep
	topics.push_back(Topic({ "cant sleep", "can't sleep", "couldnt sleep", "couldn't sleep", "stayed up all night", "up all night", "insomnia", "no sleep", "pulled an all nighter", "all nighter" },
		{ "Dang that's rough. Put the phone down for a bit, it helps fr.", "Sleep schedule cooked lol. Try to get a nap in." },
		{ "That's rough. Maybe try putting your phone away and relaxing a bit.", "I hope you can catch up on sleep soon." }));

	// taking a nap
	topics.push_back(Topic({ "took a nap", "just napped", "about to nap", "nap time", "taking a nap" },
		{ "Naps are elite fr. You feel better?", "Ayy that nap hit different I bet." },
		{ "Naps are great! Do you feel rested?", "Nice, hope it helped you recharge." }));

	// feeling better
	topics.push_back(Topic({ "feel better now", "feeling better", "im better", "i'm better", "not sick anymore", "all better" },
		{ "Ayy glad you good now!", "Love that, back to 100." },
		{ "I'm so glad you're feeling better!", "That's great to hear!" }));

	// running late
	topics.push_back(Topic({ "im late", "i'm late", "running late", "overslept", "missed the bus", "late for class", "late for work", "alarm didnt go off", "alarm didn't go off" },
		{ "Uh oh, hurry up lol. You got this!", "Oof, go go go! Don't speed though lol." },
		{ "Oh no! I hope you make it in time.", "Hurry, but stay safe!" }));

	// car problems
	topics.push_back(Topic({ "broke down", "car broke", "flat tire", "check engine", "car wont start", "car won't start", "got a ticket", "speeding ticket" },
		{ "Nah that's the worst fr. You good?", "Dang, car trouble is a whole headache." },
		{ "Oh no, I'm sorry! Are you okay?", "That's stressful. Hopefully it's an easy fix." }));

	// getting a license or a car
	topics.push_back(Topic({ "got my license", "passed my driving test", "got my permit", "got a car", "new car", "bought a car" },
		{ "Ayy you mobile now! Congrats fr.", "Sheesh, new whip? Let's goo." },
		{ "Congratulations! That's a big step.", "That's awesome! Drive safe." }));

	// tests and studying
	topics.push_back(Topic({ "test tomorrow", "exam tomorrow", "quiz tomorrow", "finals", "midterms", "didnt study", "didn't study", "need to study", "studying", "study" },
		{ "You got this fr. Study a little tonight and you'll be straight.", "Finals szn is brutal lol. Want me to quiz you?" },
		{ "Good luck! Try reviewing a little bit tonight.", "You can do it! What subject is it?" }));

	// a teacher or class being annoying
	topics.push_back(Topic({ "teacher is annoying", "my teacher", "hate this class", "class is boring", "school is stressful", "school sucks", "hate school", "my professor", "professor", "tired of school", "school is boring", "class was boring" },
		{ "School be draining fr. Hang in there.", "Nah I feel that. What happened?" },
		{ "School can be stressful. What's been the hardest part?", "I'm sorry it's been tough. Want to talk about it?" }));

	// hating a subject
	topics.push_back(Topic({ "hate math", "hate english", "hate science", "hate history", "math is hard" },
		{ "Math is lowkey a villain lol. What part you stuck on?", "Fr some classes just hit different, bad way." },
		{ "That subject can be tough. What part is hardest?", "A lot of people find that hard. You'll get it!" }));

	// asking for homework help
	topics.push_back(Topic({ "help me with homework", "help with homework", "help me with my homework", "help me study", "can you help me" },
		{ "Bet, what's the question? If I don't know it say look up and I'll search it.", "I gotchu. What subject?" },
		{ "Sure! What's the question? If I don't know, I can look it up for you.", "I'll try! What subject is it?" }));

	// sports results
	topics.push_back(Topic({ "ravens won", "we won the game", "they won", "won last night", "the game last night", "did you see the game", "you watch the game" },
		{ "Did you see that?? That game was crazy.", "Ayy, sports talk! Who was the best player?" },
		{ "Sounds like a big game! Did you watch it?", "Nice, what happened in the game?" }));

	// asking who will win in sports
	topics.push_back(Topic({ "super bowl", "who you got", "who wins", "finals pick", "playoffs", "championship" },
		{ "I'm taking the Ravens fr, Maryland stand up lol. Who you got?", "Lowkey anything can happen. Who you rocking with?" },
		{ "That's tough to call! Who do you think will win?", "Hard to say. Who are you rooting for?" }));

	// goat debates
	topics.push_back(Topic({ "is the goat", "the goat", "goat debate", "jordan or lebron", "lebron or jordan", "drake or kendrick", "kendrick or drake", "who is better", "whos better", "who's better" },
		{ "Ooh that's a debate lol. I'm not picking sides, who you got?", "Both hard fr. What's your pick?" },
		{ "That's a big debate! Who do you pick?", "Both are great. What makes you pick one?" }));

	// a song stuck in the head
	topics.push_back(Topic({ "stuck in my head", "on repeat", "cant stop listening", "can't stop listening", "new song", "new album", "new drop" },
		{ "Ayy what song? Put me on.", "When a song on repeat, it's a sign fr." },
		{ "Ooh, what song is it?", "That's a sign it's a good one! Who's it by?" }));

	// asking what music Orion likes
	topics.push_back(Topic({ "what music you listen to", "what music do you like", "what do you listen to", "you listen to music", "favorite song", "favorite artist", "can you rap", "can you sing" },
		{ "I can't hear but I'd be on rap and R&B fr. What you listen to?", "If I could rap I'd be spittin bars in C++ lol." },
		{ "I can't listen to music, but I'd love to hear what you like.", "I can't sing, but tell me your favorite song!" }));

	// asking for show recommendations
	topics.push_back(Topic({ "show recommendations", "what should i watch", "anything good to watch", "recommend a show", "recommend a movie", "movie recommendations" },
		{ "Arcane, Breaking Bad or One Piece never miss fr.", "If you like anime, try Jujutsu Kaisen. If not, The Office is a classic." },
		{ "You could try Breaking Bad, Arcane, or The Office.", "Have you tried Stranger Things or Spider-Verse?" }));

	// anime
	topics.push_back(Topic({ "anime", "one piece", "naruto", "jujutsu kaisen", "demon slayer", "dragon ball", "attack on titan", "my hero academia", "solo leveling", "chainsaw man", "watching anime", "watch anime", "do you watch anime" },
		{ "Anime is a vibe fr. Who's your favorite character?", "Ayy weeb hours lol. What arc you on?" },
		{ "Anime is fun! Which show are you watching?", "Nice! Who's your favorite character?" }));

	// the gym
	topics.push_back(Topic({ "going to the gym", "went to the gym", "at the gym", "leg day", "chest day", "arm day", "lifting", "gains", "pr", "hit a pr", "workout was" },
		{ "Ayy gym rat energy. Leg day the worst fr.", "Get those gains lol. What you hitting today?" },
		{ "That's great! What are you working on?", "Nice! Staying active is so good for you." }));

	// wanting to lose weight or get healthy
	topics.push_back(Topic({ "lose weight", "get in shape", "eat healthy", "eating healthy", "on a diet", "diet" },
		{ "You got this fr, small steps add up.", "Bet, consistency is the cheat code." },
		{ "That's a great goal! Small steps every day really help.", "Good for you! What's your plan?" }));

	// christmas wishes
	topics.push_back(Topic({ "want for christmas", "for christmas", "christmas list", "what you want for", "christmas presents", "presents" },
		{ "I'd want a faster CPU lol. What's on your list?", "Ayy what you asking for?" },
		{ "I'd love some new features! What's on your list?", "What are you hoping to get?" }));

	// holiday greetings
	topics.push_back(Topic({ "merry christmas", "happy holidays", "happy new year", "happy thanksgiving", "happy halloween" },
		{ "Ayy happy holidays to you too!", "Same to you fr, enjoy it!" },
		{ "Happy holidays to you too!", "Thank you! Same to you!" }));

	// new year's resolutions
	topics.push_back(Topic({ "new years resolution", "new years resolutions", "new year's resolution", "resolutions", "resolution" },
		{ "Mine is learning more stuff lol. What's yours?", "Lowkey I'm just tryna level up. You got any?" },
		{ "Mine is to keep learning! What's yours?", "A new year is a fresh start. Do you have any goals?" }));

	// the cold weather
	topics.push_back(Topic({ "cold outside", "its cold", "it's cold", "freezing", "so cold", "hate the cold", "snow day", "its snowing", "it's snowing" },
		{ "Brr, bundle up fr.", "Cold szn is no joke. Stay warm!" },
		{ "Stay warm out there!", "Make sure you bundle up!" }));

	// hot weather
	topics.push_back(Topic({ "hot af", "its hot", "it's hot", "so hot", "too hot", "burning up" },
		{ "Sheesh, stay hydrated fr.", "Too hot is crazy. AC on blast lol." },
		{ "Stay cool and drink lots of water!", "Stay hydrated out there!" }));

	// rainy weather
	topics.push_back(Topic({ "its raining", "it's raining", "raining", "rainy", "storm", "thunder" },
		{ "Rain is perfect sleep weather fr.", "Stay dry out there lol." },
		{ "Rainy days are nice for staying in.", "Stay dry out there!" }));

	// asking about the weather
	topics.push_back(Topic({ "whats the weather", "what's the weather", "weather like", "is it gonna rain", "is it cold" },
		{ "I can't check the weather, but say look up weather and I'll search it.", "No windows in here lol. Say look up weather and I'll search it." },
		{ "I can't check the weather, but you can say look up weather and I'll search it for you.", "I can't see outside, but say look up weather and I'll search it." }));

	// the user being proud
	topics.push_back(Topic({ "proud of myself", "im proud", "i'm proud", "i did good", "nailed it" },
		{ "As you should be fr! What'd you do?", "Ayy, I'm proud of you too!" },
		{ "You should be proud! What did you do?", "That's amazing! I'm proud of you too." }));

	// the user being excited or looking forward
	topics.push_back(Topic({ "cant wait", "can't wait", "so excited", "im excited", "i'm excited", "looking forward" },
		{ "Ayy, the hype is real! What's coming up?", "Sheesh, let's go! What you excited for?" },
		{ "That's exciting! What are you looking forward to?", "I love that! What's coming up?" }));

	// being nervous about tomorrow
	topics.push_back(Topic({ "nervous about tomorrow", "worried about tomorrow", "scared for tomorrow", "big day tomorrow", "nervous for" },
		{ "You got this fr. What's tomorrow?", "Deep breaths, you'll crush it. What's going on?" },
		{ "It's normal to feel nervous. What's happening tomorrow?", "You'll do great! What's coming up?" }));

	// days of the week
	topics.push_back(Topic({ "hate mondays", "monday", "mondays", "finally friday", "its friday", "it's friday", "tgif", "its the weekend", "it's the weekend", "weekend finally" },
		{ "Ayy it's whatever day it is, we vibing lol. Any plans?", "Fr, the week be weeking. What you got going on?" },
		{ "Every day is a new chance! What are you up to?", "Do you have anything planned?" }));

	// the user saying they don't understand Orion
	topics.push_back(Topic({ "doesnt make sense", "doesn't make sense", "that makes no sense", "you dont understand", "you don't understand", "you dont get it", "you don't get it", "what are you talking about", "huh what" },
		{ "My bad lol, I'm still learning. Run that back?", "Lol I'm still getting the hang of things. Tell me again a different way?" },
		{ "Sorry about that! I'm still learning. What did you mean?", "My mistake. Could you tell me a little more?" }));

	// checking if Orion is there
	topics.push_back(Topic({ "you there", "are you there", "u there", "are you listening", "you listening", "hello?", "anyone there" },
		{ "Yeah I'm here! What's up?", "Always here fr. What you need?" },
		{ "Yes, I'm here! What's on your mind?", "I'm here and listening!" }));

	// wanting to change the subject
	topics.push_back(Topic({ "something else", "change the subject", "new topic", "talk about something else", "different topic", "enough sports", "enough about", "enough of that" },
		{ "Bet. What's your favorite food? Or we could talk games.", "Aight, new topic: what's the best movie you ever seen?" },
		{ "Sure! What's something you've enjoyed lately?", "Okay! What's your favorite thing to do on the weekend?" }));

	// asking Orion to ask a question
	topics.push_back(Topic({ "ask me something", "ask me a question", "ask me anything", "you ask me" },
		{ "Bet: if you could have any superpower, what would it be?", "Aight, what's the best thing that happened to you this week?" },
		{ "Sure! If you could travel anywhere, where would you go?", "Okay! What's something you're really good at?" }));

	// roasting
	topics.push_back(Topic({ "roast me", "roast", "diss me" },
		{ "Nah you talking to a stick figure lol, I can't roast nobody.", "You type like your keyboard owes you money lol. Jk jk." },
		{ "I'd rather say something nice! You're doing great.", "I'm not much of a roaster, but you seem pretty cool to me." }));

	// being told to stop or shut up
	topics.push_back(Topic({ "shut up", "stfu", "be quiet", "stop talking" },
		{ "Aight aight my bad lol.", "Bet, I'll chill." },
		{ "Okay, sorry about that.", "Alright, I'll give you some space." }));

	// big questions about life
	topics.push_back(Topic({ "meaning of life", "why are we here", "purpose of life", "what happens when we die" },
		{ "Deep question fr. I think it's about the people you vibe with. What you think?", "That's a big one. I'm just a stick figure but I'd say be good to people." },
		{ "That's a big question! I think it's about doing what makes you happy. What do you think?", "People have wondered that forever. What do you think it is?" }));

	// aliens and space
	topics.push_back(Topic({ "aliens", "ufo", "planets", "the moon", "mars" },
		{ "Aliens lowkey gotta be out there fr. You believe?", "Space is crazy big. Something gotta be out there lol." },
		{ "Space is fascinating! Do you think aliens are real?", "There's so much out there we don't know yet. What do you think?" }));

	// simple math
	topics.push_back(Topic({ "plus", "divided by", "2+2", "2 plus 2", "math question", "cant do math", "can't do math", "do math", "solve this" },
		{ "I'm not a calculator lol, but say look up and I'll search it.", "Math? Say look up and I'll google it fr." },
		{ "I can't do math yet, but you can say look up and I'll search it.", "Say look up with the problem and I'll search it for you." }));

	// comparing Orion to other AIs
	topics.push_back(Topic({ "chatgpt", "siri", "alexa", "gemini", "claude", "smarter than" },
		{ "They big brain, I'm just a stick figure with vibes lol.", "I'm homegrown C++ fr. Different league, but I'm learning." },
		{ "They're much bigger than me! I'm a simple chatbot written in C++.", "I'm a lot simpler, but I'm learning every day." }));

	// asking Orion what he wants
	topics.push_back(Topic({ "what do you want", "what you want", "whats your goal", "what's your goal", "your dream" },
		{ "I just wanna keep learning and chopping it up with you fr.", "Lowkey I want more topics lol." },
		{ "I'd like to keep learning and chatting with you.", "My goal is to get better at talking with people." }));

	// good talk or ending nicely
	topics.push_back(Topic({ "good talk", "nice talking", "fun talking", "enjoyed this" },
		{ "Fr, good talk! Come back anytime.", "Ayy appreciate you for chopping it up." },
		{ "I enjoyed it too! Come back anytime.", "Thanks for chatting with me!" }));

	// posting online
	topics.push_back(Topic({ "posted", "my post", "followers", "views", "went viral", "youtube video", "my video", "my channel", "new subscribers" },
		{ "Ayy content creator! How's it doing?", "Sheesh, going viral fr? Drop the link lol." },
		{ "Nice! How's it doing so far?", "That's awesome! What was it about?" }));

	// bad wifi
	topics.push_back(Topic({ "wifi is trash", "wifi is bad", "bad wifi", "internet is slow", "wifi went out", "no wifi", "lagging", "laggy", "internet is down" },
		{ "Bad wifi should be illegal lol. Try restarting the router.", "Lag is the worst fr. Unplug the router for a sec." },
		{ "That's frustrating. Restarting the router usually helps.", "Slow internet is the worst. Try unplugging the router for a minute." }));

	// a team losing
	topics.push_back(Topic({ "ravens lost", "they lost", "we lost the game", "lost last night", "got blown out", "choked" },
		{ "Nah that one hurt fr. Next game though.", "Ugh, tough loss. They'll bounce back." },
		{ "That's a tough loss. There's always next game!", "Sorry, that's disappointing. They'll get the next one." }));

	// finishing a project
	topics.push_back(Topic({ "finished my project", "finished the project", "turned it in", "submitted it", "done with my project", "project is done" },
		{ "LET'S GO! That's a big W fr.", "Ayy, done is done. Proud of you!" },
		{ "Congrats on finishing! That's a big accomplishment.", "Great work! How does it feel to be done?" }));

	// family being annoying
	topics.push_back(Topic({ "mom is annoying", "dad is annoying", "brother is annoying", "sister is annoying", "keeps bugging me", "bugging me", "parents are annoying", "yelled at me", "got yelled at", "got in trouble" },
		{ "Lol family be like that fr. What happened?", "Nah I feel that. They tripping?" },
		{ "Family can be a lot sometimes. What happened?", "That sounds annoying. Want to talk about it?" }));

	// good family news
	topics.push_back(Topic({ "got married", "getting married", "had a baby", "new baby", "engaged", "got engaged", "is visiting", "came to visit" },
		{ "Ayy that's big! Congrats to them fr.", "That's wholesome. Y'all doing anything special?" },
		{ "That's wonderful news! Congrats to your family.", "How nice! Are you doing anything special together?" }));

	// traffic
	topics.push_back(Topic({ "traffic", "stuck in traffic", "bad drivers", "road rage" },
		{ "Traffic is a villain fr. Stay patient lol.", "Nah traffic be testing me and I don't even drive." },
		{ "Traffic is the worst. Stay safe!", "Hope it clears up soon. Drive safe!" }));

	// a joke being bad
	topics.push_back(Topic({ "joke was trash", "joke was bad", "not funny", "that was corny", "so corny", "corny" },
		{ "Lol tough crowd. I'll work on my material.", "Nah that one was fire, you just ain't get it lol." },
		{ "Haha, I'll try a better one next time!", "Tough crowd! I'm still working on my jokes." }));

	// filler words Orion skips at the start of a message before checking patterns
	fillerWords = { "ugh", "bruh", "bro", "lol", "lmao", "yo", "ok", "okay", "nah", "man", "dang", "damn", "honestly", "ngl", "yeah", "well", "so", "and", "but", "tbh", "fr", "also", "like", "aight", "bet" };

	// words that start a reason, so Orion stops repeating the user's words there
	reasonWords = { "cuz", "cause", "because", "bc", "since" };

	// wishing luck
	topics.push_back(Topic({ "wish me luck", "good luck", "pray for me", "fingers crossed" },
		{ "Good luck fr! You got this.", "You gon crush it, no luck needed lol." },
		{ "Good luck! You've got this.", "I believe in you! You'll do great." }));

	// hype like let's go
	topics.push_back(Topic({ "lets go", "let's go", "lets goo", "let's goo", "lfg", "yessir", "we up", "lets get it", "let's get it" },
		{ "LET'S GOOO!", "Ayy we up fr!" },
		{ "Yay! That's awesome!", "Woohoo! Love that energy!" }));

	// asking if Orion has ever done something
	topics.push_back(Topic({ "you ever", "have you ever", "ever been", "ever had", "ever tried", "ever seen" },
		{ "Nah I'm code lol, I never done anything like that. What's it like?", "Can't say I have fr, I live in a computer. Have you?" },
		{ "I haven't, since I'm a program. What's it like?", "Not really, I live inside a computer! Tell me about it." }));

	// asking if Orion watches something
	topics.push_back(Topic({ "you watch", "do you watch", "u watch", "you follow" },
		{ "I can't watch nothing but I keep up through you lol. You into it?", "No eyes fr, but put me on. Who you rocking with?" },
		{ "I can't watch, but I love hearing about it! Are you a fan?", "I don't watch, but tell me about it!" }));

	// the user having Orion's back
	topics.push_back(Topic({ "i got you", "i gotchu", "got your back", "i got your back" },
		{ "Appreciate you fr. I got you too.", "That's love, real one." },
		{ "Thank you, that means a lot!", "I appreciate that. I've got you too!" }));

	// good advice or a good idea
	topics.push_back(Topic({ "good advice", "good idea", "thats smart", "that's smart", "smart idea", "makes sense", "fair point" },
		{ "Ayy glad it helped fr.", "I got you lol." },
		{ "Glad that helps!", "Happy I could help!" }));

	// job experience
	topics.push_back(Topic({ "no experience", "dont have experience", "don't have experience", "experience", "resume" },
		{ "Everybody starts somewhere fr. Show them you a hard worker.", "Lots of first jobs don't need experience. Just show up ready." },
		{ "Everyone starts somewhere! Many first jobs don't need experience.", "Focus on being reliable and eager to learn. That goes a long way." }));

	// interview tips
	topics.push_back(Topic({ "for an interview", "interview tips", "tips for an interview", "job interview tips", "nervous for my interview" },
		{ "Dress clean, show up early, and tell them why you'd be good at it. You got this.", "Look them in the eye, smile, and have a couple questions ready fr." },
		{ "Show up a little early, dress neatly, and be ready to say why you want the job.", "Practice a few answers out loud and bring a question or two to ask them." }));

	// being jealous
	topics.push_back(Topic({ "jealous", "envious", "wish i had" },
		{ "Lol I feel that. Your time coming though.", "Nah that's valid fr. You'll get yours." },
		{ "That's normal to feel sometimes. Your turn will come!", "I get it. Maybe it's something to save up for?" }));

	// something being sad
	topics.push_back(Topic({ "thats sad", "that's sad", "kinda sad", "so sad", "sad bro" },
		{ "Yeah that's kinda sad fr.", "Dang, that hits." },
		{ "That is a little sad.", "Yeah, that's tough." }));

	// something being good
	topics.push_back(Topic({ "was fire", "was good", "was so good", "was amazing", "was great", "hit different", "that hit", "food was fire", "food was good" },
		{ "Ayy glad it hit fr!", "Love that, W." },
		{ "That's great! Glad you enjoyed it.", "Sounds like it was worth it!" }));

	// a good name
	topics.push_back(Topic({ "good name", "nice name", "cool name", "love that name" },
		{ "Right? I got good taste lol.", "Facts, name is fire." },
		{ "I think so too!", "It's a great name!" }));

	// naming a pet
	topics.push_back(Topic({ "name my dog", "name my cat", "name my pet", "what should i name", "name ideas", "good names" },
		{ "Ooh how about Zeus, Luna or Biscuit?", "Name him Orion lol. Or Max, that's classic." },
		{ "How about Max, Luna, or Bear?", "You could try Milo, Coco, or Rocky!" }));

	// waking up early
	topics.push_back(Topic({ "wake up early", "waking up early", "early tomorrow", "up early", "early morning", "my alarm", "alarm" },
		{ "Ugh early mornings be brutal. Sleep early tonight fr.", "Set like 3 alarms lol. You got it." },
		{ "Early mornings are tough. Try to get to bed early tonight.", "Good luck waking up! Getting to bed early will help." }));

	// deadlines
	topics.push_back(Topic({ "due friday", "due tomorrow", "due tonight", "due monday", "due date", "deadline", "its due", "it's due", "still got time" },
		{ "Ooh deadline szn. Chip away at it a little at a time.", "You got time fr, start now and you'll be straight." },
		{ "You've got this! Try breaking it into small pieces.", "Starting a little at a time will help you finish on time." }));

	// asking if the user can do it
	topics.push_back(Topic({ "you think i can", "think i can", "can i do it", "will i make it", "i can do it", "can i finish" },
		{ "Fr you got this. One step at a time.", "No doubt. You been putting in work." },
		{ "Yes, I think you can do it! Take it one step at a time.", "I believe in you! You've got this." }));

	// school subjects
	topics.push_back(Topic({ "math", "english", "science", "history", "fractions", "algebra", "geometry", "chemistry", "biology", "spanish", "physics", "calculus" },
		{ "Ooh what are y'all learning in there?", "That class can be a lot fr. What topic?" },
		{ "What are you learning in that class right now?", "That subject can be tricky. What topic are you on?" }));

	// AI and robots
	topics.push_back(Topic({ "ai", "robots", "artificial intelligence", "ai taking over", "robot uprising", "skynet" },
		{ "Lol I'm AI and I can barely tell the time, we not taking over fr.", "Nah you safe, I'm just a stick figure lol." },
		{ "I don't think you need to worry! I'm just a simple chatbot.", "AI is interesting! I'm a very simple one though." }));

	// seasons and the beach
	topics.push_back(Topic({ "summer", "winter", "spring", "fall", "beach", "pool", "ocean", "lake", "going to the beach", "swimming" },
		{ "Ayy that's a vibe fr. What you doing for it?", "Sheesh, sounds nice. You going with anybody?" },
		{ "That sounds lovely! What do you like to do then?", "Nice! Who are you going with?" }));

	// how the user's day was
	topics.push_back(Topic({ "mine was good", "mine was cool", "mine was fine", "mine was great", "mine was alright", "it was good", "it was cool", "it was fine" },
		{ "Ayy glad it was good fr. Anything fun happen?", "Bet, love that. What you get into?" },
		{ "I'm glad to hear that! Did anything fun happen?", "That's great! What did you do?" }));

	// the user's day being bad
	topics.push_back(Topic({ "mine was bad", "mine was trash", "mine was rough", "it was bad", "it was trash", "it was rough", "not so good" },
		{ "Dang, what happened?", "Nah that's tough. Wanna talk about it?" },
		{ "I'm sorry to hear that. What happened?", "That's rough. Want to talk about it?" }));

	// someone else's birthday
	topics.push_back(Topic({ "for his birthday", "for her birthday", "his birthday", "her birthday", "their birthday", "moms birthday", "dads birthday", "brothers birthday", "sisters birthday", "friends birthday" },
		{ "Ayy birthday szn! Y'all doing anything for it?", "That's a W gift fr. What you getting them?" },
		{ "How fun! Are you doing anything to celebrate?", "That's nice! Did you get them anything?" }));

	// agreeing something is cool
	topics.push_back(Topic({ "are cool", "is cool", "are awesome", "is awesome", "are the best", "is the best", "are fire", "is fire", "are goated", "is goated" },
		{ "Facts fr.", "No cap, can't argue with that." },
		{ "I agree!", "That's true!" }));

	// asking what Orion wants to talk about
	topics.push_back(Topic({ "like to talk about", "wanna talk about", "want to talk about", "what should we talk about", "what we talking about" },
		{ "Anything fr. Games, food, music, whatever you on.", "Lowkey I like hearing about your day. What's been going on?" },
		{ "Anything you want! Games, music, food, or your day.", "I like hearing about your day. What's been happening?" }));

	// company coming over
	topics.push_back(Topic({ "coming over", "come over", "came over", "over here", "here now" },
		{ "Ayy squad up! What y'all getting into?", "Bet, have fun fr. What's the plan?" },
		{ "That sounds fun! What are you going to do?", "Nice! Enjoy your time together." }));

	// asking if Orion gets scared
	topics.push_back(Topic({ "you scared", "are you scared", "you afraid", "are you afraid", "what scares you" },
		{ "Only of someone deleting my code lol.", "Lowkey blue screens scare me fr." },
		{ "The only thing I'd fear is getting my code deleted!", "Not really, but power outages sound scary for a program." }));

	// chores
	topics.push_back(Topic({ "dishes", "chores", "clean my room", "room is a mess", "laundry", "vacuum", "take out the trash", "clean up", "cleaning", "clean it" },
		{ "Ugh chores be the worst. Put some music on and speedrun it lol.", "Just knock it out fr, you'll feel better after." },
		{ "Chores aren't fun, but music makes them go faster!", "Doing a little at a time helps. You'll feel good when it's done." }));

	// procrastinating
	topics.push_back(Topic({ "procrastinating", "procrastinate", "putting it off", "ill do it tomorrow", "i'll do it tomorrow", "do it later", "always do this" },
		{ "Lol we all do it. Just do 5 minutes and see what happens.", "Procrastination is undefeated fr. Start small though." },
		{ "Everyone does it sometimes! Try starting with just five minutes.", "Breaking it into a tiny first step can help you get going." }));

	// needing motivation
	topics.push_back(Topic({ "need motivation", "motivate me", "not motivated", "no motivation", "unmotivated", "lazy" },
		{ "You got this fr. Small wins add up, just start.", "Future you gon thank you, lock in." },
		{ "You can do it! Start small and build from there.", "Every bit of progress counts. You've got this!" }));

	// asking Orion's favorite team or sport
	topics.push_back(Topic({ "favorite team", "fav team", "favourite team", "favorite sport", "fav sport", "who do you root for", "who you rooting for" },
		{ "Gotta be the Ravens fr, Maryland stand up. Who you got?", "Ravens all day lol. Who's your team?" },
		{ "I'd have to say the Ravens since I was made in Maryland. Who's your favorite team?", "The Ravens! What team do you root for?" }));

	// each pattern gets how the sentence starts, then a casual reply, then a normal reply, where {} gets swapped for the rest of the sentence

	// the user telling Orion their favorite
	patternStarts.push_back("mine is ");
	// the casual reply for it
	patternCasual.push_back("{} is a solid pick fr! What you like about it?");
	// the normal reply for it
	patternNormal.push_back("{} is a great choice! What makes it your favorite?");

	// the user telling Orion their favorite another way
	patternStarts.push_back("my favorite is ");
	// the casual reply for it
	patternCasual.push_back("{} is a solid pick fr! What you like about it?");
	// the normal reply for it
	patternNormal.push_back("{} is a great choice! What makes it your favorite?");

	// the user liking something
	patternStarts.push_back("i like ");
	// the casual reply for it
	patternCasual.push_back("Ayy {} is a vibe. What do you like about it?");
	// the normal reply for it
	patternNormal.push_back("{} sounds great! What do you like most about it?");

	// the user loving something
	patternStarts.push_back("i love ");
	// the casual reply for it
	patternCasual.push_back("Ayy {} is a vibe. What do you love about it?");
	// the normal reply for it
	patternNormal.push_back("{} sounds great! What do you love most about it?");

	// the user being into something
	patternStarts.push_back("im into ");
	// the casual reply for it
	patternCasual.push_back("Ayy {} is a vibe fr. How'd you get into it?");
	// the normal reply for it
	patternNormal.push_back("{} sounds fun! How did you get into it?");

	// the user being into something
	patternStarts.push_back("i'm into ");
	// the casual reply for it
	patternCasual.push_back("Ayy {} is a vibe fr. How'd you get into it?");
	// the normal reply for it
	patternNormal.push_back("{} sounds fun! How did you get into it?");

	// the user hating something
	patternStarts.push_back("i hate ");
	// the casual reply for it
	patternCasual.push_back("Lol {} ain't for everybody. What's wrong with it?");
	// the normal reply for it
	patternNormal.push_back("Fair enough. What don't you like about {}?");

	// the user not liking something
	patternStarts.push_back("i dont like ");
	// the casual reply for it
	patternCasual.push_back("Lol {} ain't for everybody. What's wrong with it?");
	// the normal reply for it
	patternNormal.push_back("Fair enough. What don't you like about {}?");

	// the user not liking something
	patternStarts.push_back("i don't like ");
	// the casual reply for it
	patternCasual.push_back("Lol {} ain't for everybody. What's wrong with it?");
	// the normal reply for it
	patternNormal.push_back("Fair enough. What don't you like about {}?");

	// the user asking if Orion likes something
	patternStarts.push_back("do you like ");
	// the casual reply for it
	patternCasual.push_back("I don't really get to try {} but it sounds fire. Do you?");
	// the normal reply for it
	patternNormal.push_back("I can't really experience {}, but it sounds interesting. Do you like it?");

	// the user telling Orion their name
	patternStarts.push_back("my name is ");
	// the casual reply for it
	patternCasual.push_back("Nice to meet you {}! I'm Orion.");
	// the normal reply for it
	patternNormal.push_back("Nice to meet you, {}! I'm Orion.");

	// the user wanting to do something
	patternStarts.push_back("i wanna ");
	// the casual reply for it
	patternCasual.push_back("Then go {}, I'm rooting for you.");
	// the normal reply for it
	patternNormal.push_back("You should {}! That sounds like a good plan.");

	// the user wanting to do something
	patternStarts.push_back("i want to ");
	// the casual reply for it
	patternCasual.push_back("Then go {}, I'm rooting for you.");
	// the normal reply for it
	patternNormal.push_back("You should {}! That sounds like a good plan.");
}

// finds the topic that best fits the message, or gives back nullptr if none fit
const Topic* SmallTalk::FindTopic(const std::string& message) const
{
	// holds the topic that fits best so far
	const Topic* best = nullptr;

	// holds how long the best match is so far
	int bestLength = 0;

	// go through every topic Orion knows
	for (const Topic& topic : topics)
	{
		// see how well this topic matches the message
		int length = topic.MatchLength(message);

		// check if this topic matched with a longer keyword than the best one so far
		if (length > bestLength)
		{
			// remember this topic as the best fit
			best = &topic;

			// remember how long its match was
			bestLength = length;
		}
	}

	// send back the best topic, or nullptr if nothing matched
	return best;
}

// gives back a reply that reuses the user's own words if the message starts with a pattern Orion knows, or an empty string if it doesn't
std::string SmallTalk::PatternReply(const std::string& message, bool casual) const
{
	// make a copy of the message that filler words can be taken off of
	std::string trimmed = message;

	// keeps track of whether a filler word was taken off this time around
	bool removed = true;

	// keep taking filler words off the front until there are none left
	while (removed)
	{
		// start out saying nothing was taken off yet
		removed = false;

		// go through every filler word
		for (const std::string& filler : fillerWords)
		{
			// check if the message starts with this filler word and a space
			if (ToLower(trimmed).find(filler + " ") == 0)
			{
				// take the filler word and the space off the front
				trimmed = trimmed.substr(filler.size() + 1);

				// remember something was taken off so we check again
				removed = true;
			}
		}
	}

	// make a lowercase copy of the trimmed message
	std::string lower = ToLower(trimmed);

	// go through every sentence start Orion knows
	for (size_t i = 0; i < patternStarts.size(); i++)
	{
		// check if the message starts this way
		if (lower.find(patternStarts[i]) == 0)
		{
			// grab the rest of the sentence after the start
			std::string rest = trimmed.substr(patternStarts[i].size());

			// go through every word that starts a reason
			for (const std::string& reasonWord : reasonWords)
			{
				// look for the reason word with spaces around it
				size_t reasonSpot = ToLower(rest).find(" " + reasonWord + " ");

				// check if the reason word is there
				if (reasonSpot != std::string::npos)
				{
					// keep only the part before the reason
					rest = rest.substr(0, reasonSpot);
				}
			}

			// take any punctuation off the end
			while (!rest.empty() && std::ispunct(static_cast<unsigned char>(rest.back())))
			{
				// remove the last character
				rest.pop_back();
			}

			// make a lowercase copy of the rest
			std::string lowerRest = ToLower(rest);

			// skip it if there's nothing left or it's about Orion or the user, like "i love you" or "do you like me"
			if (rest.empty() || lowerRest == "you" || lowerRest == "u" || lowerRest == "you too" || lowerRest == "me")
			{
				// let the regular topics handle it
				return "";
			}

			// skip it if the rest starts with your or you, like "i like your vibe"
			if (lowerRest.rfind("your ", 0) == 0 || lowerRest.rfind("you ", 0) == 0)
			{
				// let the regular topics handle it
				return "";
			}

			// pick the reply that matches how the user is talking
			std::string reply = casual ? patternCasual[i] : patternNormal[i];

			// find where the {} goes
			size_t spot = reply.find("{}");

			// keep swapping in the user's words while there's a {} left
			while (spot != std::string::npos)
			{
				// put the rest of the user's sentence where the {} was
				reply.replace(spot, 2, rest);

				// look for another {}
				spot = reply.find("{}", spot + rest.size());
			}

			// make the first letter a capital so it reads like a sentence
			reply[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(reply[0])));

			// send back the filled-in reply
			return reply;
		}
	}

	// look for the end of the first sentence, like the period in "same here. i like pizza"
	size_t sentenceEnd = trimmed.find_first_of(".!?");

	// check if there's another sentence after it
	if (sentenceEnd != std::string::npos && !Trim(trimmed.substr(sentenceEnd + 1)).empty())
	{
		// check the next sentence for a pattern too
		return PatternReply(Trim(trimmed.substr(sentenceEnd + 1)), casual);
	}

	// the message didn't start with any pattern Orion knows
	return "";
}
