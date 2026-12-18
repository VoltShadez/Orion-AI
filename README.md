# Project & Portfolio 1

### David Perez

Hello my name is David Perez. I am a student from Maryland. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>

## Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

Overview - What I worked on this past week
<br>
Improvements - What changes, refinements, or refactoring I completed
<br>
Challenges - What problems did I have & how I'm addressing them
<br>
Accomplishments - What is something I "leveled up" on this week
<br>
Next Steps - What I plan to prioritize and do next

<br>

### Week 1

**Overview - What I worked on this past week**  
This week I got Orion off the ground. I set up the repo, the dev branch and the project board with all my issues. Then I built the Visual Studio project and got started on the code. Orion has a Response class, a Brain class, a User class and a ChatBot class, plus a main menu with options to chat, teach him something, see what he knows, check your profile and view chat history.

**Challenges - What problems did I have & how I'm addressing them**  
The build succeeds, but some components are not performing as expected in the runtime environment. A small number of responses are not aligning with expectations and select parts of the interface do not function correctly. I am stepping through the code sequentially to locate the source of these issues, rather than starting and rewriting the entire implementation.

**Accomplishments - What is something I "leveled up" on this week**  
I gained proficiency in segmenting code across h and cpp files and establishing the necessary interactions between various classes, such as the ChatBot, the Brain, and the User, among others. I also developed efficiency in working from the dev branch and maintaining organization via the board.

**Next Steps - What I plan to prioritize and do next**  
Initially, I am working on bug resolution. After that phase is complete, I am aiming to finalize the message count and chat history features, as well as implement input validation for the menu options, plus adding the capability to delete a learned response from the system.

<br>

### Week 2

**Overview - What I worked on this past week**  
I spent the week working on bugs with Orion and finishing what was left off from Week 1. Fixing:  
Bugs with Orion: Orion missing his first reply when he finds a match, the message count not saving, the bye reply message and bye reply keyword switched, the menu not taking Exit, and Orion forgetting the wrong reply when I told him to forget one.  
Features: Ignoring upper case and lower case in the keyword check. I implemented a reusable input check I can call from the menus, the ability to teach Orion something new during a chat, and the ability to have him forget something he learned.  
Tracking: I started a changelog so I can track what I'm fixing.

**Challenges - What problems did I have & how I'm addressing them**  
The trickiest bugs to fix were the ones that when I compiled, I didn't get any errors, but when Orion ran, he didn't behave as I expected, like missing the first reply he found and saved. Instead of rewriting everything, I debugged by going through each function and testing changes before I moved on. Chat history didn't advance as much this week as I had hoped and I'll take it into next week.

**Accomplishments - What is something I "leveled up" on this week**  
I have developed my ability to debug further by seeing what my code actually does as opposed to what I think it's doing. I also implemented one reusable function for input checks instead of repeating the same code in every menu, which is better because it is shorter and more efficient to write. I also stayed up to date and recorded all of the fixes I did on my developer branch and on my project board.

**Next Steps - What I plan to prioritize and do next**  
Before Week 3 begins I'm finishing chat history (#14). Next comes having Orion ask if you are his main user on the first run and remember your answer between runs (#25, #26), and having one reply be able to work for more than one keyword (#15).

<br>

### Week 3

**Overview - What did you work on this week?**  
The main work for this week has been getting Orion to actually learn things and addressing every error I ran into in the process. I started with fixing three errors from last week and worked on making Orion easy to talk to, storing his brain to a file so it stays after he shuts down, and making him remember his primary user across sessions.

**Improvements - What changes, refinements, or refactoring did you complete?**  
- I've implemented a change where Orion saves everything he learns to a brain.txt file, and loads it up when he starts, so he does not forget it if the program ends.
- When you first run Orion, he asks if you're his primary user. After that, he asks "is this you?" and greets you back with the number of messages he has and the time you last spoke to him.
- He now speaks in a more casual manner, with 6 possible back-up replies chosen randomly and different greetings and goodbyes.
- Chat history now shows how many entries it contains and can be cleared.
- I've split my massive Chat() function into IsExit(), TeachFromChat() and SaveToHistory(), each of which performs a single job.
- I took the lowercase loop that was copied five times and made it one ToLower() function that everything uses.

**Challenges - What obstacles did you encounter, and how are you addressing them?**  
The challenge I have run into most during this week is the various kinds of errors. I've had a simple compile error because of a missing semi-colon, then a link error which did not reference any line of code. As it turned out this was caused by a function which had `Brain::` missing in front of the call to it. Once the program built, I had the problem of forgotten replies returning when Orion was re-started. It only took a while to discover this by opening the brain.txt and discovering it was writing to the end of the file instead of overwriting the file. There was also the problem of IntelliSense still displaying errors even if the build was fine, and this problem was solved by simply closing and reopening the solution.

**Accomplishments - What is something you learned, improved, or leveled up on this week?**  
I leveled up on telling the different kinds of errors apart. A compile error points right at the line, a linker error means something doesn't match between the header and the cpp, and a logic error builds fine but does the wrong thing, so I have to test it to find it. I also got a lot better with files, using ofstream and ifstream to save and load Orion's brain and the main user. And I learned that cleaning up code means making it simpler without changing what it does, like turning five copies of the same loop into one ToLower() function.

**Next Steps - What do you plan to complete before Week 4?**  
The most important goal I have for Week 4 is that Orion should now match the way you talk. If you enter with a particular energy or slang he should pick up on it and respond in the same way to you. I also have plans to add New Profile and Load Profile functionality and address the problem of message count only being saved when you select Exit and not when closing the window.

<br>

### Week 4 - Final Stand-Up

**Overview - What did you accomplish this past week?**  
This week I finished Orion. I fixed the chat loop so he stops safely if the input closes, made him save the message count after every message, and turned him into a stick figure that waves when you say hi or bye and blinks after every reply. I gave him everyday conversation with over 200 topics so he talks naturally without being taught from scratch, and he matches how you talk, casual or normal. He can also look things up in Google, and I added New Profile and Load Profile so he remembers more than one person. I also built and published my portfolio on GitHub Pages.

**Project Wrap-Up - What did you finish, polish, or improve before submitting your final project?**  
Before submitting I did a full round of final testing: every menu option, bad input like letters, decimals and blank lines, closing the input at every prompt, and over 300 real chat messages. That testing found a few small bugs that I fixed, like saying bye not leaving the chat, names that were only spaces getting saved, and long replies wrapping and breaking the stick figure. I also updated my changelog, retook my final screenshots, and kept my project board up to date until everything was in Done.

**Challenges - What obstacles did you face, and how did you overcome them?**  
The biggest challenge was getting Orion to pick the right reply. Short keywords kept catching the wrong messages, like "my car broke down" getting a reply about money because of the word "broke." I fixed it by matching whole words only, choosing the longest keyword that matches, and testing hundreds of real messages to find what didn't fit. Another challenge was Visual Studio showing errors even though the build worked. I learned that was IntelliSense being out of date, and reopening the solution fixed it.

**Biggest Takeaway - Looking back, what was the most valuable thing you learned during this course?**  
The most valuable thing I learned is how to take a project from an idea to a finished program by breaking it into small pieces. Planning issues, working on a dev branch, committing often and testing as I went made a big project feel manageable. I also learned that testing with real input finds the bugs I would never think of on my own.

**Future Development - If you continued this project after the course, what would you build or improve next?**  
If I kept working on Orion, I would give him memory of what we were just talking about so follow-up messages make sense. I would also have him read search results back to me instead of only opening the browser, and eventually give him a real window with buttons instead of a console.
