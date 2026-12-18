# Orion Changelog

A running list of what changed in Orion and why.

## Week 4

### Dec 17

- Added New Profile and Load Profile (#35). A new Profiles class saves every profile to profiles.txt, so Orion can remember more than one person.
- On startup Orion shows the most recent profile first with when you last talked, then the other saved profiles, Make a new profile, and Just visiting.
- The menu is 1-9 now: 7 is New profile, 8 is Load profile, 9 is Exit. Switching profiles saves the current one first.
- The old mainuser.txt gets brought over into profiles.txt automatically the first time.
- Moved AskName and GetNow from main.cpp into Input so ChatBot can use them, and added SetMessageCount to User.
- The profile screen shows Last login and Saved profile.
- Added profiles.txt to .gitignore.
- Retook images/final-run.png with the new profile list and 1-9 menu, and trimmed the old menu off the top of images/final-features.png.
- Final testing (#42): ran every menu option, bad menu input (letters, decimals, negatives, huge numbers, blank), teach, re-teach, forget, chat history and clearing it, profile, guest mode, look up, the time, and closing the input at every prompt. Also re-ran over 300 everyday chat messages.
- Saying just "bye", "gtg" or "bye bro" in chat now takes you back to the menu after Orion waves, instead of staying in the chat.
- "exit" still works with extra spaces, capitals or punctuation, like "  EXIT! ".
- Names get their spaces trimmed, and a name with no letters like "123" asks again. Blank still skips to Friend.
- Teaching trims spaces too, so a keyword or reply that's only spaces doesn't get saved, and a keyword with a | in it is turned down since | splits the keyword and reply in the brain file.
- The time reads 3:47 PM and December 7 instead of 03:47 PM and December 07.
- Added Trim and HasLetter helpers to Input.
- Orion checks every sentence for a pattern now, so "same here. i like pizza" gets the pizza reply instead of only "Same here!".
- Added a favorite team topic. It's the Ravens.
- Added images/final-run.png and images/final-features.png.
- Long replies used to wrap around the console and mess up the stick figure when he blinked or waved. Orion now splits long lines into pieces that fit next to him (WrapLine) and moves the cursor up the right number of lines when he redraws.

### Dec 16
- Orion now saves the main user after every chat message, so the message count isn't lost if you close the window with the X instead of picking Exit (#40).
- Moved the mainuser.txt file name into User.h so main.cpp and ChatBot use the same one.
- Orion comes alive as a little stick figure next to his replies. He waves when you say hi or bye (and when he greets you or says bye at Exit), and blinks after every other reply. The animation draws his pose, pauses with sleep_for, then moves the cursor back up 3 lines with \x1b[3A to draw the next pose over it (#41).
- Orion knows basic conversation now without being taught. A new Topic class holds a list of keywords plus casual and normal replies, and a new SmallTalk class loads 35 everyday topics like greetings, how you're doing, what you've been up to, school, games, music, food, jokes and more. One topic can have many keywords, and the longest matching keyword wins so the most specific topic is picked (#15).
- Grew Orion's small talk to 64 topics, adding feelings (happy, mad, lonely, nervous, sick), family, friends, pets, birthdays, holidays, cars, phones, money, sleep, advice and conversation flow like "not much", "same", "fr?", "wow", "facts", "why" and "idk".
- Orion can answer with your own words. If you start with "i like", "i love", "i hate", "do you like", "my name is" or "i wanna", he builds his reply around what you said, like "Pizza sounds great! What do you like most about it?"
- Orion tells you your name if you ask "what's my name", and questions he can't answer get a question reply that points you to look up or teach.
- Orion matches how you talk. If your message has slang like yo, bro, ngl, fr or lol, he answers casual. If not, he answers normal (#37).
- Orion can look things up. Start a message with look up, search or google and he opens a Google search for it in your browser (#28).
- Orion only learns when you say teach. He doesn't ask "wanna teach me?" on every message anymore, so TeachFromChat was removed. Anything you teach him still comes first over his built-in topics.
- Orion can tell you the time and date when you ask.
- Removed the 3 starter replies from main since SmallTalk covers them now.
- Grew small talk to 105 topics so everyday talk flows: slang like no cap, bussin, mid, sus, cooked, rizz and lowkey, reactions like im dead and bruh, brb, im back, just woke up, good and bad news, fun facts, and questions about Orion like are you alive, do you sleep and do you like me.
- Orion keeps the conversation going when he doesn't know a topic. Instead of asking you to say it another way, he says things like "Interesting! What happened next?"
- Added a Simplify helper to Input that lowercases and drops apostrophes, so "what's" and "whats" match the same keyword.
- More slang, hello and bye words, like gtg, ttyl, good night and gm.
- Orion treats a message as a question when it starts with words like how, what, who, can or do, even if you don't type a question mark.
- Added topics for "tell me about yourself", where Orion came from, long days, and "sounds fun", plus "per usual" and "been living" for same old. Swapped out "What happened next?" since it didn't fit most messages.
- Ran over 300 everyday messages through Orion, like what people say about work, school, games, food, sports, social media, family, dating, chores, weather and the holidays, and fixed every reply that didn't fit. Small talk grew to over 200 topics.
- Split broad topics into specific ones so replies fit better, like coding going well vs coding going badly, winning vs losing a game, getting paid vs being broke, and having plans vs staying in.
- Took out keywords that caught the wrong messages, like "later" (so "store later" isn't a goodbye), "cold" (so "I got a cold" goes to feeling sick) and "broke" (so "my car broke down" goes to car trouble).
- Orion skips filler words like ugh, bruh and lol at the start, so "ugh i hate fractions" still gets a pattern reply. He also stops at reason words like cuz, and knows "mine is" so he can reply to your favorites.
- Simplify cuts long repeated letters down to two, so "lets gooooo" and "lets goo" match the same.

### Dec 15
- Fixed Orion getting stuck in the chat loop forever if the input closed. Every getline that reads from cin now checks if it worked, so the chat loop, teaching from chat, the Teach menu and the name prompt all back out safely instead of looping (#39).
- Tested closing the input in the middle of a chat, while teaching, and at the name prompt. Orion goes back to the menu and closes like normal every time.

## Week 3

### Dec 13
- Made one ToLower() function in Input and used it in GetYesNo, FindKeyword and Matches instead of copying the same lowercase loop five times.
- Tested the menu with bad input like 3abc, abc3, 3.5, -1, 99 and banana. All of it gets rejected and asks again.
- Added Milestone3.md with system design and input validation, and the Week 3 stand-up to the README.

### Dec 12
- Fixed a missing semicolon in the backup replies that stopped the build.
- Fixed a linker error from MakeLine being written without Brain:: in front of it.
- Fixed Orion's brain adding to the end of brain.txt instead of replacing it, which made forgotten replies come back and filled the file with duplicates.
- Fixed TeachFromChat giving back the opposite answer, so Orion doesn't go quiet when you say no anymore and doesn't add an extra reply after learning.
- Fixed clearing chat history only removing half the lines by using clear().
- Orion asks if you're his main user the first time he runs and saves you to mainuser.txt.
- When the main user comes back, Orion welcomes them back with their message count and when they last talked.
- Anyone who isn't the main user can still talk to Orion as a guest, they just don't get saved.

### Dec 9
- Orion talks more natural now, with laid-back replies and more backup replies picked at random.
- Orion greets you and says bye a few different ways instead of the same line every time.
- Orion saves what he knows to brain.txt and loads it when he starts, so he remembers between runs.
- Teaching, re-teaching and forgetting all save his brain right away.
- The starter responses only get added the first time, when there's no brain file yet.

### Dec 7
- Fixed UpdateReply changing a copy instead of the real response, so Orion now keeps the new reply when you re-teach him.
- Fixed GetYesNo lowercasing the wrong string, so Y and YES work now.
- Fixed whole-word matching to check the letter after the keyword too, so "hi" no longer matches "high".
- Chat history now shows the total number of lines and asks if you want to clear it.
- Split Chat() into smaller functions: IsExit, TeachFromChat and SaveToHistory.

## Week 2

### Dec 3
- Fixed forgetting a response. Orion was showing the wrong keyword when you made him forget something, and could crash when you picked the last one on the list.
- "exit" now works no matter how you type it (exit, Exit, EXIT) so you don't get stuck in chat.
- Clearer menu prompts and friendly messages when chat history or Orion's knowledge is empty.

### Dec 2
- Fixed FindMatch starting at 1, which skipped the first thing Orion learned.
- Fixed the message count never going up in your profile.
- Keyword matching now ignores capital letters, so "Hello" matches "hello".
- Fixed the bye response having the keyword and reply swapped.
- Moved the number input check into its own Input file so it can be reused anywhere.
- Orion can learn during chat. If he doesn't know what you said, he asks if you want to teach him.
- Added a menu option to make Orion forget something he learned.

## Week 1

### Nov 29
- Fixed the menu not accepting 6 to exit.
- Added the Version Control doc and Week 1 stand-up.

### Nov 25 - Nov 29
- Set up the Visual Studio project.
- Added the Response, Brain, User and ChatBot classes.
- Built the main menu with chat, teach, view knowledge, profile and history.
