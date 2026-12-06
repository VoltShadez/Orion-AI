# Project & Portfolio 1

### David Perez

Hello my name is David Perez. I am a student from Maryland. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>

## Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

Overview - What I worked on this past week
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
