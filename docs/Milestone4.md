# Milestone 4 - Orion

**David Perez**

This milestone was about finishing Orion. I wanted him to feel like a real chatbot you could just talk to, without teaching him from the ground up, and I wanted him stable enough that nothing you type can break him.

## My Plan

At the start of the week I split the work into small issues and put them on my board as Week 4:

- Leave the chat loop if the input closes (#39), from Kari's Milestone 3 feedback
- Save the message count after each chat (#40)
- Show Orion waving when he greets you (#41)
- Test every menu path, invalid input and exit (#42)
- Have Orion match how you talk (#37), moved up from the Backlog
- Support more than one keyword per reply (#15), look things up online (#28), and New Profile and Load Profile (#35), all moved out of the Backlog once the core work was done

Everything required for the final version is in Done, and nothing is left in the Backlog.

## Final Features Added

- **Everyday conversation (#15).** Orion knows over 200 everyday topics, like school, work, games, food, sports, family, weather, the holidays and slang, without being taught. Each topic has a list of keywords and its own replies. If more than one keyword matches, he picks the longest one so the most specific topic wins.
- **Sentence patterns.** Messages that start with things like "i like", "i hate", "do you like", "mine is" or "my name is" get a reply that uses your own words back, like "Pizza sounds great! What do you like most about it?" He checks every sentence in a message, so "same here. i like pizza" still gets the pizza reply.
- **Matches how you talk (#37).** If you use slang like yo, bro, fr, no cap or lowkey, he answers casual. If you don't, he answers normal. Every topic has a casual set and a normal set of replies.
- **Stick figure Orion (#41).** Orion is a small stick figure drawn next to his reply. He waves when you say hi or bye, and blinks after his other replies.
- **Look things up (#28).** Start a message with "look up", "search" or "google" and Orion opens a Google search for the rest of your message in your browser.
- **Profiles for more than one person (#35).** A new Profiles class saves everyone to profiles.txt. On startup Orion lists the most recent profile first with when you last talked, then the other saved profiles, Make a new profile and Just visiting. The menu now has New profile (7) and Load profile (8). Switching profiles saves the current one first. My old mainuser.txt profile was brought over automatically.
- **Time.** Ask what time it is and Orion tells you the time and date.
- **Teaching only when you ask.** Orion used to ask "would you teach me?" on every message he didn't know. Now he keeps the conversation going on his own, and teaching only starts when you say "teach" in chat or pick Teach Orion.

## System Design

| File | What it does |
|---|---|
| Response | One thing Orion was taught: a keyword and a reply. `Matches()` checks if the keyword is in a message as its own word. |
| Brain | Holds the Response objects Orion was taught, and saves and loads them from brain.txt. |
| Topic | **New.** One everyday topic: its keywords, casual replies and normal replies. `MatchLength()` gives back how long the best matching keyword is, and `GetReply()` picks a random reply. |
| SmallTalk | **New.** Holds a vector of Topic objects and the sentence patterns. `FindTopic()` finds the topic with the longest match and `PatternReply()` handles patterns like "i like". |
| User | The person talking to Orion: name, message count, last login, and if they have a saved profile. |
| Profiles | **New.** Holds a vector of User objects, saves and loads them from profiles.txt, finds a profile by name, and finds the most recent one. |
| ChatBot | Connects everything. It has pointers to the Brain, the User and the Profiles, and a SmallTalk object of its own. It runs chat, teach, forget, profile, history, the profile menus and the stick figure. |
| Input | The reusable input checks, `GetNumber()` and `GetYesNo()`, plus `ToLower()`, `Simplify()`, `Trim()`, `HasLetter()`, `AskName()` and `GetNow()`. |
| main.cpp | Loads the brain and profiles, lets you pick who's talking, and runs the menu loop. |

**How a reply gets picked:** something you taught Orion always comes first. Then he checks the time, your name, sentence patterns, and the everyday topics. If nothing matches, he uses a backup reply that keeps the conversation going, and a different one if your message is a question.

## Refactoring

- **Composition with SmallTalk and Topic.** Instead of one giant list of if statements in ChatBot, each topic is its own Topic object inside SmallTalk. Adding a topic is one `push_back`, and ChatBot only calls `FindTopic()` and `PatternReply()`.
- **Pointers to shared objects.** ChatBot has a pointer to the Profiles the same way it already had pointers to the Brain and the User, so the profile menus can save and switch users without main() doing it.
- **AskName() and GetNow() moved into Input.** They used to be in main.cpp. Moving them let ChatBot use them for New profile.
- **Simplify() helper.** It lowercases text, takes out apostrophes, and cuts long repeated letters down to two. `Matches()` uses it, so "what's" matches "whats" and "gooooo" matches "goo".
- **Trim() and HasLetter() helpers.** One place to clean up names and taught keywords instead of checking spaces in each function.
- **CleanMessage(), IsExit() and IsGoodbye().** One function cleans a message, and the exit and goodbye checks both use it.
- **WrapLine().** Splits long replies into pieces that fit next to the stick figure.
- **Removed the starter replies and TeachFromChat().** SmallTalk covers everyday talk now, so main.cpp only loads the brain, and the "teach me?" prompt that came up on every unknown message is gone.

## Bug Fixes

- **Chat got stuck if the input closed (#39).** Every `getline` in the chat loop, teach and the name prompt now checks if the input closed and leaves safely.
- **Message count was lost when closing with the X (#40).** The profile saves after every message now, not just when you pick Exit.
- **Saying "bye" didn't leave the chat.** Orion waved but stayed in the chat, so the next menu number was read as a message. Now if your whole message is a goodbye, like "bye", "gtg" or "bye bro", he waves and you go back to the menu. "I said bye to my mom" still stays in the chat.
- **Long replies broke the stick figure.** When a reply was wider than the console it wrapped onto another line, and the blink only moved the cursor up 3 lines, so copies of the line were left behind. `WrapLine()` fixes it, and the redraw moves up the right number of lines.
- **Wrong topics matched.** "my car broke down" got a money reply because of "broke", "I got a cold" got a weather reply, and "might go to the store later" counted as goodbye. I removed or moved the keywords that caused it and added specific topics.
- **Names with only spaces were saved.** Orion would say "Yo    , what's good?". Names get trimmed now, and a name with no letters asks again.
- **Teaching a keyword or reply of only spaces.** Those got saved and Orion would reply with nothing. They're turned down now.
- **A keyword with a | broke the brain file.** The | splits the keyword and reply when brain.txt loads, so those keywords are turned down.
- **The time read 03:47 PM and December 07.** It reads 3:47 PM and December 7 now.

## Usability Updates

- The stick figure makes it clear who's talking and makes Orion feel alive.
- Orion answers the way you talk instead of one stiff style.
- Messages that start with how, what, who, can or do count as questions even without a question mark, so they get a question reply.
- Backup replies keep the conversation going, like "I hear you. What else is going on with you?", instead of asking you to say it another way.
- "exit" works with extra spaces, capitals or punctuation, and the chat prompt says you can type exit or bye.
- Filler words at the start, like ugh, bruh or lol, are skipped before checking patterns.
- The startup list shows who talked last and when, so picking your profile is one number.
- The profile screen shows your last login and if you have a saved profile.

## Testing

I tested the whole program, not just the newest features:

| Area | What I tested | Result |
|---|---|---|
| Main menu | 1-9, then 0, 10, -1, 3.5, 3abc, abc, blank, spaces, a huge number | Valid numbers work, everything else asks again |
| Startup | First run, saving a profile, guest, picking a saved profile, new profile, duplicate name, bad numbers | All worked |
| Profiles | New profile, load profile, cancel with 0, picking the profile already loaded, moving my old mainuser.txt over | All worked |
| Chat | Over 300 everyday messages across three practice conversations | Only 5 got a backup reply, and those still made sense |
| Teach and forget | Teach, re-teach with yes and no, forget, cancel, keywords and replies of only spaces, a keyword with a pipe character | All worked |
| History | View, clear with yes and no | All worked |
| Look up | "look up how to make pancakes", and "I look up to my dad" (should not search) | Both correct |
| Exit | 9 from the menu, exit and bye in chat, closing the input at every prompt | Leaves safely every time |
| Old bugs | FindMatch skipping the first reply, message count, the bye keyword, Exit not working, forgetting the wrong reply | All still fixed |

Final screenshots are in /images:
- **final-build.png**: Rebuild All succeeded with 0 errors.
- **final-run.png**: the startup profile list, the welcome back, and the 1-9 menu.
- **final-features.png**: the stick figure, small talk, the time, a long reply wrapping, and teaching Orion something new.

## Commits This Week

- Make Orion stop safely if the input closes instead of getting stuck! (Dec 15)
- Save the main user after every chat so closing the window doesn't lose the message count! (Dec 16)
- Add stick figure Orion, everyday small talk, slang matching and look up (Dec 16)
- Final testing fixes, bye goes back to the menu, long replies wrap, and final screenshots! (Dec 17)
- Add New Profile and Load Profile so Orion remembers more than one person (Dec 17)
- Final screenshots with the profile menu! (Dec 17)

## What I'd Do Next

- Give Orion memory of what we were just talking about, so follow-up messages make sense
- Have him read search results back instead of only opening the browser
- A real window with buttons instead of the console
