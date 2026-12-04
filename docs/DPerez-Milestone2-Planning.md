> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**  
→ Orion, my learning and helping chatbot

**What does your program currently do? (1–3 sentences)**  
→ Orion is a chatbot that runs in the console that learns from you and helps you out. He talks with you and answers based on the keywords he knows, and if he doesn't know something you can teach him. You can teach him from the menu or while you're chatting, see everything he knows, make him forget stuff, check your profile and look at your chat history. The goal is for him to also look things up when you tell him to, for when he doesn't know something or you don't know it either.

---
## 🔍 Current Progress Check

**What is working right now?**  
→ Right now the menu works and checks your input, you can chat with Orion, and you can teach him from the menu or in the middle of a chat. His keyword matching doesn't care about capital letters anymore. You can also see what he knows, make him forget something, see your message count in your profile, and look at your chat history while the program is open.

**What is NOT working or incomplete?**  
→ When the program closes Orion forgets everything, even who you are, so he can't tell if you're his main user yet. Each reply can only have one keyword right now, so if I want "hi" and "hello" to do the same thing I have to teach him twice. Chat history also only lasts while the program is open and there's no way to clear it. He also can't look anything up yet, so if neither of us knows the answer he's stuck.

**What feels confusing or messy in your code?**  
→ My Chat() function in ChatBot is getting pretty long since it handles talking, teaching and the history all in one spot. Also the yes/no question during chat only takes a couple exact answers and doesn't really check the input like my menu numbers do.

---
## 🚀 Feature Planning

List the features you plan to add or improve this week.

### Feature 1
**Name:**  
→ Remembering the main user (#25 and #26)

**What does this feature do?**  
→ The first time you run the program, Orion asks if you're going to be his main user. If you say yes, he saves your name to a file. Then next time you open it he loads that file and says hi to you by name instead of asking all over again. If someone else is using him they can make a new profile.

**Why is this feature important?**  
→ The whole idea of Orion is that he learns from the person using him, kind of like a newborn getting to know someone. That doesn't really work if he forgets you every time you close the program.

---
### Feature 2
**Name:**  
→ More than one keyword per reply (#15)

**What does this feature do?**  
→ One reply can be tied to a few different keywords. So "hi", "hello" and "hey" can all get the same greeting instead of me having to teach him three separate times.

**Why is this feature important?**  
→ It lets Orion understand more ways people say the same thing, it keeps "View what Orion knows" from filling up with repeats, and it makes teaching him quicker.

---

### Feature 3 (optional)
**Name:**  
→ Looking things up when asked (#28)

**What does this feature do?**  
→ When Orion doesn't know something, or you don't know it either, you can tell him to look it up. He searches online, tells you what he found, and then saves it to his brain so next time he already knows the answer without looking it up again.

**Why is this feature important?**  
→ This is what makes Orion a helping chatbot and not just a learning one. Right now he only knows what I teach him, so if neither of us knows something he can't help. Being able to look stuff up means he can actually help you and keep learning on his own.

---
## 🧩 System Design Updates

**Will you need to create any new classes? If so, which ones?**  
→ I'll probably need one new class called Research that handles looking things up online and giving the answer back to Orion. Everything else fits into the classes I already have. Saving and loading the main user will go in my User class, and I might add a yes/no check to my Input file next to GetNumber.

**Will you modify any existing classes? How?**  
→ User is getting functions to save and load the main user's name from a text file. Response is going from one keyword to a list of keywords, and Matches() will check all of them. Brain's AddResponse() will need to take more than one keyword. ChatBot is getting the clear history option and a way to tell Orion to look something up, and I want to break Chat() up into smaller functions so it's easier to follow. When Orion looks something up, ChatBot will hand the answer to Brain so he learns it.

**What data structures will you use (vectors, 2D vectors, etc.)?**  
→ Vectors for Orion's responses, the chat history, the default replies and the new keyword list in each Response. A text file to save the main user's name between runs, and strings to hold what Orion finds when he looks something up.

---
## 🔄 Program Flow

**Describe how a user interacts with your program:**

1. Program starts → Orion checks if there's a main user saved. If there is, he says hi by name. If not, he asks for your name and if you're going to be his main user.
2. User chooses → Something from the main menu: chat, teach, see what Orion knows, check your profile, look at chat history, make Orion forget something, or exit.
3. Program responds → Orion does whatever you picked, like chatting and learning new replies, listing what he knows, or showing the history. If he doesn't know something while you're chatting, you can teach him or tell him to look it up.
4. Loop/next step → After that the menu comes back up until you pick Exit, then Orion says bye to you by name.

---
## 🎯 Usability Improvements

How will you make your program easier to use this week?

- Clearer prompts:  
→ Tell the user exactly what to type, like "type y or n" or "type a number from 1 to 7", and give an example when teaching Orion more than one keyword.

- Better error handling:  
→ Add a yes/no check so if someone types something random during chat it asks again instead of just counting it as no. Also make sure nothing breaks the first time the program runs and the main user file isn't there yet.

- Improved menu/navigation:  
→ Add the clear history option and make sure every option goes back to the main menu with a quick message so you always know where you're at.

---
## ⚠️ Potential Challenges

**What do you think will be the hardest part this week?**  
→ Probably saving and loading the main user from a file, because it has to work the first time when there's no file yet and still not break if something's wrong with it. Changing Response to use a list of keywords is also going to touch Brain and ChatBot, so I have to be careful not to mess up the matching that already works. Looking things up online is going to be the biggest challenge since I've never had a C++ console program connect to the internet before, so I'll have to research how to do that first.

**What is your plan if you get stuck?**  
→ Go through the code with the debugger one function at a time like I did with last week's bugs, look back at my File IO lessons from Systems Programming, and ask in Discord or go to office hours if I'm still stuck.

---

## 📈 Level Up Goal

**What skill are you focusing on improving this week?**  
→ Saving and loading data with files so my program can remember stuff after it closes.

**What will you do to improve it?**  
(e.g., tutorial, practice, debugging, office hours)  
→ Go over my File IO notes, practice reading and writing a small text file before I put it in Orion, and test the first run and coming back separately so I know both actually work.

---
## 🗓️ Task Breakdown (GitHub Issues Planning)

List the tasks you plan to create as GitHub Issues:

- [ ] #25 Ask if this is Orion's main user on first run
- [ ] #26 Remember the main user between runs (save and load the name from a file)
- [ ] #15 Support more than one keyword per reply
- [ ] #28 Look things up online when asked, and save what he finds to his brain
- [ ] #14 Finish chat history (number the lines, show the count, add a clear option)
- [ ] New: Add a yes/no input check to my Input file
- [ ] New: Break ChatBot::Chat() up into smaller functions

---

## 🔥 Final Check

Before you start coding, ask yourself:

- [x] Do I know what I’m building this week?
- [x] Do I know where to start?
- [x] Did I break my work into small tasks?

If yes → start coding 🚀
If no → refine your plan first

---
## 😈 Final Thought

> Plan it now… or debug it later.
