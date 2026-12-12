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

**Milestone 4 (next week):**
- Have Orion match how you talk, so he picks up your energy and the words you use and talks back the same way (#37)
- New Profile and Load Profile so more than one person can be saved (#35)
- One reusable ToLower() function instead of copied loops (#36)
- More than one keyword per reply (#15)
- Look things up online when asked (#28), if Kari says it's allowed

## Refactoring

- **Split Chat() into smaller functions.** Chat() was handling talking, teaching and saving history all in one big function. I broke it into IsExit(), TeachFromChat() and SaveToHistory() so each part does one job and is easier to read and fix.
- **Exit check uses _stricmp.** Instead of making a lowercase copy and comparing it, IsExit() uses _stricmp like we learned in PG2, which is shorter and does the same thing.
- **Clearing history uses clear().** I was erasing lines one at a time in a loop, which skipped every other line. clear() removes everything in one line.
- **Saving the brain replaces the file.** The save used to add to the end of brain.txt, so it kept growing. Now it rewrites the whole file every time, so the file always matches what Orion knows.
- **Main user setup moved into its own functions.** GetNow(), AskName() and SetUpUser() in main.cpp keep main() short and easy to follow.

## Features Added

- **Orion remembers what he learns (#16, #17).** Everything Orion knows is saved to brain.txt and loaded when he starts. Teaching, re-teaching and forgetting all save right away. The starter replies only get added the first time.
- **Main user (#25, #26).** The first time Orion runs, he asks your name and if you're his main user. If you are, he saves you to mainuser.txt. Next time he asks "is this you?" and welcomes you back with your message count and the last time you talked. Anyone else can still use him as a guest.
- **Natural talk (#32).** Orion has more laid-back replies, six backup replies picked at random, and different greetings and goodbyes.
- **Clear chat history.** Chat history shows how many lines there are and asks if you want to clear it.

## Classes and Data

- **Brain** holds a vector of Response objects and now saves and loads them with ofstream and ifstream.
- **User** now has a last login and a main user flag, and can save and load itself.
- **ChatBot** connects the Brain and the User, and uses both to greet the main user back.
- **Response** checks whole-word keyword matches.
- **Input** has GetNumber() and GetYesNo(), the reusable try/catch input checks from the Day 3 lecture.

## Bugs Fixed

| Bug | Fix |
|---|---|
| Build stopped on a missing semicolon | Added the semicolon in the backup replies |
| Linker error for MakeLine | Added Brain:: and const so it matches the header |
| Forgotten replies came back after restarting | Saving replaces the file instead of adding to the end |
| Orion went quiet when you said no to teaching him | TeachFromChat gives back the right true/false |
| Clearing history only cleared half | Used history.clear() |

## Testing

I tested every menu with letters, symbols, negative numbers and numbers outside the menu. I also tested teaching, re-teaching and forgetting, then restarting Orion to make sure everything stayed. I tested the main user saying yes, a guest saying no, and the main user coming back and seeing their message count.

Screenshots are in the images folder: milestone3-run (successful build) and milestone3-features (Orion running).
