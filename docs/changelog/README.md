# Orion Changelog

A running list of what changed in Orion and why.

## Week 4

### Dec 16
- Orion now saves the main user after every chat message, so the message count isn't lost if you close the window with the X instead of picking Exit (#40).
- Moved the mainuser.txt file name into User.h so main.cpp and ChatBot use the same one.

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
