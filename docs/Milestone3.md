# Milestone 3 - Orion

**David Perez**

This milestone was about getting Orion to actually remember things between runs, cleaning up my code, and fixing every bug I found along the way.

## My Plan

When I looked back at Milestones 1 and 2, the features themselves didn't take that long. What slowed me down was bugs that compiled fine but didn't work right when I ran Orion. So for this milestone I focused on getting each feature working and tested before moving on, instead of starting a bunch of things at once.

**Milestone 3 (this week):**
- Save Orion's brain to a file (#16)
- Load Orion's brain from a file (#17)
- Ask if you're Orion's main user on the first run (#25)
- Remember the main user between runs (#26)
- Make Orion talk more natural (#32)
- One reusable ToLower() function instead of copied loops (#36)

**Milestone 4 (next week):**
- Have Orion match how you talk, so he picks up your energy and the words you use and talks back the same way (#37)
- New Profile and Load Profile so more than one person can be saved (#35)
- More than one keyword per reply (#15)
- Look things up online when asked (#28), if it's allowed
- Save the message count even when the window is closed with the X instead of picking Exit

## Features Added

- **Orion remembers what he learns (#16, #17).** Everything Orion knows is saved to brain.txt and loaded when he starts. Teaching, re-teaching and forgetting all save right away. The starter replies only get added the first time, when there's no brain file yet.
- **Main user (#25, #26).** The first time Orion runs, he asks your name and if you're his main user. If you are, he saves you to mainuser.txt. Next time he asks "is this you?" and welcomes you back with your message count and the last time you talked. Anyone else can still use him as a guest, they just don't get saved.
- **Natural talk (#32).** Orion has more laid-back replies, six backup replies picked at random, and different greetings and goodbyes so he doesn't say the same line every time.
- **Clear chat history.** Chat history shows how many lines there are and asks if you want to clear it.

## System Design

Orion is split into classes that each have one job. main.cpp only sets things up and runs the menu.

| File | What it does |
|---|---|
| Response | One thing Orion knows: a keyword and the reply that goes with it. `Matches()` checks if the keyword is in a message as its own word. |
| Brain | Holds a vector of Response objects. Adds, finds, updates and removes them, and now saves and loads them from brain.txt. |
| User | The person talking to Orion: name, message count, last login and if they're the main user. Can save and load itself from mainuser.txt. |
| ChatBot | Connects everything. It has a pointer to the Brain and a pointer to the User, and runs chat, teach, forget, profile and history. |
| Input | The reusable input checks, `GetNumber()` and `GetYesNo()`, plus the new `ToLower()` helper. |
| main.cpp | Loads the brain, sets up the user, greets them, and runs the menu loop. |

**What changed in the design this week:**
- **Brain owns its own file.** `Save()` and `Load()` live inside Brain, so nothing else needs to know how brain.txt is laid out. Each line is `keyword|reply`, and `MakeLine()` builds that line in one place.
- **User owns its own file.** `Save()` and `Load()` live inside User and write the name, message count and last login on their own lines.
- **Main user setup moved out of main().** `GetNow()`, `AskName()` and `SetUpUser()` each do one step, so main() stays short and easy to follow.
- **ChatBot works with the main user.** `Greet()` checks if you're the main user to welcome you back, and the profile shows if you're the main user or just visiting.
- **Saved files stay off GitHub.** brain.txt and mainuser.txt are in .gitignore, since they're my own data and not part of the code.

## Refactoring

- **One ToLower() function instead of five copied loops (#36).** The same loop that turns text lowercase was copied five times: once in `GetYesNo()`, twice in `Brain::FindKeyword()` and twice in `Response::Matches()`. I moved it into one `ToLower()` function in Input and made all of them call it. Each loop became one line, 46 lines came out and 32 went in, and if the lowercase check ever needs to change it only changes in one spot. Orion still works exactly the same.
- **Split Chat() into smaller functions.** Chat() was handling talking, teaching and saving history all in one big function. I broke it into `IsExit()`, `TeachFromChat()` and `SaveToHistory()` so each part does one job and is easier to read and fix.
- **Exit check uses _stricmp.** Instead of making a lowercase copy and comparing it, `IsExit()` uses `_stricmp` like we learned in PG2, which is shorter and does the same thing.
- **Clearing history uses clear().** I was erasing lines one at a time in a loop, which skipped every other line. `clear()` removes everything in one line.
- **Saving the brain replaces the file.** The save used to add to the end of brain.txt, so it kept growing. Now it rewrites the whole file every time, so the file always matches what Orion knows.

## Input Validation

All number input in Orion goes through one function, `GetNumber(min, max)`, which uses the Day 5 try/catch approach with processed-character tracking:

1. It reads the whole line with `getline`, so nothing is left behind in `cin`. I don't use `cin.clear()` or `cin.ignore()` anywhere.
2. `stoi(input, &used)` turns the text into a number, and `used` holds how many characters it was able to use.
3. If `used` isn't the same as the length of the input, something extra was typed after the number, so it throws and asks again. That's what stops `5abc` from being taken as 5.
4. If the number is outside the menu's range, Orion says which numbers he takes and asks again.
5. `invalid_argument` catches text that isn't a number at all, and `out_of_range` catches numbers too big to fit in an int.

`GetYesNo()` works the same way for yes/no questions. It reads the whole line, makes it lowercase with `ToLower()`, and only takes y, yes, n or no.

If the input ever closes, both functions give back a safe answer (Exit, or no) instead of looping forever.

**What I tested on the main menu (1-7):**

| Input | What happened |
|---|---|
| 3 | Accepted |
| 3abc | "That's not a number. Try again" |
| abc3 | "That's not a number. Try again" |
| 3.5 | "That's not a number. Try again" |
| -1 | "Please pick a number from 1 to 7" |
| 99 | "Please pick a number from 1 to 7" |
| banana | "That's not a number. Try again" |
| (just Enter) | "That's not a number. Try again" |
| 99999999999 | "That number is too big. Try again" |
| Several bad entries in a row | Keeps asking each time, no crash or infinite loop |
| YES / Yes / y for yes or no questions | All count as yes |

## Bugs Fixed

| Bug | Fix | Why |
|---|---|---|
| Re-teaching Orion didn't stick | `UpdateReply()` changes the real response instead of a copy | The new reply was lost right after being set |
| Y and YES didn't count as yes | `GetYesNo()` lowercases the answer it actually checks | It was lowercasing the wrong string |
| "hi" matched inside "high" | `Matches()` checks the letter after the keyword too | Whole-word matching only checked the letter before |
| Build stopped on a missing semicolon | Added the semicolon in the backup replies | Compile error |
| Linker error for MakeLine | Added `Brain::` and `const` so it matches the header | The compiler saw it as a different function |
| Forgotten replies came back after restarting | Saving replaces the file instead of adding to the end | brain.txt kept the old lines |
| Orion went quiet when you said no to teaching him | `TeachFromChat()` gives back the right true/false | The true and false were swapped |
| Clearing history only cleared half | Used `history.clear()` | Erasing in a loop skipped every other line |

## Testing

I rebuilt Orion in Visual Studio after every change. I tested every menu with letters, symbols, decimals, negative numbers and numbers outside the menu (see the table above). I also tested teaching, re-teaching and forgetting, then restarting Orion to make sure everything stayed. I tested the main user saying yes, a guest saying no, and the main user coming back and seeing their message count. After the ToLower refactor I tested that capital letters still match, that YES still counts as yes, and that teaching HELLO still finds the hello Orion already knows.

Screenshots are in the images folder: milestone3-run (successful build) and milestone3-features (Orion running).
