# Milestone 2 - Orion

**David Perez**

This week was about making Orion actually work the way he should and adding the features I didn't get to in Week 1.

## Features Added This Week

- **Teaching during chat:** When Orion doesn't know what you said, he asks if you want to teach him. You type the reply and he uses it from then on.
- **Forgetting:** New menu option to make Orion forget something he learned. It shows a numbered list and you pick which one to remove.
- **Capital letters don't matter:** "Hello", "hello" and "HELLO" all match the same keyword now.
- **Exit works however you type it:** exit, Exit or EXIT all get you out of chat.
- **Yes/no check:** When Orion asks if you want to teach him, he keeps asking until you answer yes or no instead of treating anything else as no.
- **Whole-word matching:** Keywords only match as their own word, so "hi" doesn't go off inside "this".
- **Updating a reply:** If you teach Orion something he already knows, he shows what he says now and asks if you want to swap in the new reply.

## Changes to Code Structure

- **New Input files (Input.h / Input.cpp):** I moved the number check into its own `GetNumber(min, max)` function so I can reuse it anywhere. The main menu and the forget menu both use it now instead of having their own copies. I also added `GetYesNo()` next to it so any yes/no question can reuse it.
- **Response:** `Matches()` turns both the message and the keyword into lowercase and checks for whole words. Added `SetReply()` so a reply can be changed.
- **Brain:** Added `RemoveResponse()` so Orion can forget, `FindKeyword()` to check if he already knows a keyword, and `UpdateReply()` to change its reply. Fixed `FindMatch()` starting at 1, which skipped the first thing he learned.
- **ChatBot:** Chat now asks to teach Orion when he doesn't have a match. Teach checks if Orion already knows the keyword first. Added a function for the forget option.
- **User:** Fixed the message count so it actually goes up.

## Usability Improvements

- **Input validation:** `GetNumber` uses try/catch with `stoi` like the Day 3 lecture. Letters, symbols, extra characters and numbers outside the menu all get a message and ask again. No crashes and no infinite loops.
- **Yes/no questions:** You get told to type y or n instead of your answer quietly counting as no.
- **Clearer prompts:** The menus say exactly what to type, and Orion tells you when chat history or his knowledge is empty instead of showing nothing.
- **Exit in any case:** You can't get stuck in chat because of how you typed exit.

## What Changed and Why

| What changed | Why |
|---|---|
| Fixed FindMatch skipping the first response | Orion was ignoring the first thing he learned |
| Fixed the message count | Your profile always showed 0 messages |
| Fixed the bye response | The keyword and reply were swapped |
| Fixed the menu not taking Exit | You couldn't leave the program from the menu |
| Fixed forgetting the wrong response | Orion showed the wrong keyword and could crash on the last item |
| Reusable input check | So bad input can't break any menu, and I don't repeat code |
| Teaching during chat | So Orion can learn without leaving the chat |
| Yes/no check | So a typo doesn't count as no |
| Whole-word matching | So short keywords don't match inside other words |
| Updating a reply | So teaching Orion something he knows doesn't save a duplicate |

## Testing

I tested every menu with letters, symbols, negative numbers, numbers outside the options and repeated bad input. Orion asks again every time instead of crashing or looping.

More details are in my changelog at `docs/changelog/README.md`.
