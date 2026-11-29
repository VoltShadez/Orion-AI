# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".

<br>

## COS119 Project & Portfolio 1

- **David Perez**
- **November 30, 2026**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- `clear`: Clear the Screen
- `pwd`: Print the "Working Directory" so you can see what folder you're in
- `ls`: List files and folders
- `ls -a`: List files and folders, including invisible files (the ones that start with a dot)
- `ls -lah`: List all files and folders, in human readable form (shows sizes like KB and MB)
- `cd foldername`: Change directory
- `cd /`: Change directory, go to root directory
- `cd ~`: Change directory and go to user home directory
- `cd ..`: Change directory, go up one folder level
- `cd ../..`: Change directory, go up two folder levels
- `cd ~/Desktop`: Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

When I dragged the folder into the window after typing cd, it filled in the whole path to that folder for me. When I hit Enter it took me right into that folder, and running pwd showed I was in it. It's a quick way to get into a folder without having to type out the whole path.

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

- **Local:** This is basically just saving copies of your files on your own computer, like making a new folder or saving it as "v2". It's simple but it's really easy to mess up and save over the wrong thing.

- **Centralized (CVCS):** Everyone works off one main server and checks out the code they're working on. It's nice because everyone can see who's working on what, but if that server goes down nobody can work, and if there's no backup the whole history can be lost. Examples are CVS, Subversion and Perforce.

- **Distributed (DVCS):** Everyone has a full copy of the whole repo on their own computer. If the server dies, anyone's copy can be used to bring it back. This is what Git is, and other examples are Mercurial and Bazaar.

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- `git clone <repo url>`: Clone a repository
- `git config --global user.name "Your Name"`: Set-up a global user name
- `git config --global user.email "you@example.com"`: Set-up a global email address (to match my GitHub account email)
- `git status`: Shows the current state of your directory and staging area
- `git add <file>` or `git add .`: Add modified files to the next commit
- `git commit -m "your message"`: Make a commit with a new message
- `git log`: Show my commit history
- `git help`: Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

1. Go to the repo on GitHub, click the green **Code** button and copy the **HTTPS** link.
2. In Terminal, use `cd` to go to the folder where I want the repo to be.
3. Run `git clone` and paste the HTTPS link.
4. The first time I push, Git asks me to sign in to GitHub. I sign in through the browser window that pops up (or use a personal access token since GitHub doesn't take regular passwords anymore).
5. After that I can `git pull` and `git push` normally.

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>
  It tells Git which files and folders to leave out so they never get added or pushed. That way the repo only has the stuff that actually matters, like the code, and not junk files from your computer or your editor.

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>
  It's a hidden file Mac makes in folders to remember stuff like icon positions and view settings. It has nothing to do with the project, so you ignore it so it doesn't clutter the repo or show up in everyone's changes.

- What other file or folder would you want to add to a .gitignore file and why?
  <br>
  Since I use Visual Studio, I'd ignore the `.vs` folder and the `x64`/`Debug` build folders. They get made every time you open or build the project, they can be huge, and anyone who clones the repo can just build it themselves.

<br>

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

The Version Control research activity in FSO helped the most since it broke down the three types in a way that was easy to follow. The Git Commands cheat sheet was good for double checking commands, and the starter docs in my repo walked through cloning with HTTPS and setting up the .gitignore.

**Terminal Commands**  
[Bash Cheat Sheet](https://learncodethehardway.org/unix/bash_cheat_sheet.pdf)  
[Command Line Crash Course](https://learnpythonthehardway.org/book/appendixa.html)

**Three Types of Version Control**  
Version Control research activity (COS119, Full Sail Online)

**Git Commands**  
[Git Commands Cheat Sheet](https://education.github.com/git-cheat-sheet-education.pdf)  
[Install and Set Up Git](01_getting_started/2_2_install_setup_git.md)

**Connecting to GitHub using Terminal**  
[Cloning Your Repo](01_getting_started/2_4_clone_course.md)  
[Creating a Personal Access Token](https://docs.github.com/en/github/authenticating-to-github/keeping-your-account-and-data-secure/creating-a-personal-access-token)

**Using .gitignore and Why it's Important**  
[Ignoring Files](https://help.github.com/articles/ignoring-files/)  
[Stop letting .DS_Store slow you down](https://www.jeffgeerling.com/blogs/jeff-geerling/stop-letting-dsstore-slow-you)
