# Hangman — Console-Based Word Guessing Game

**FOCP-I (C Programming) Mini Project**  
**Course:** B.Tech Computer Science & Engineering  
**University:** The NorthCap University  
**Team Name:** Bomb Squad  

---

## About the Project

Hangman is a console-based word-guessing game developed in C. The computer randomly picks a secret word from a chosen category and displays it as hidden underscores. The player guesses one letter at a time to uncover the complete word before running out of allowed wrong attempts.

---

## Features

* **Menu-Driven Console Interface:** Start New Game, Rules & Scoring, and Exit options with live session tracking (Wins, Losses, and Total Score).
* **Four Word Categories:**
  * Countries
  * Food
  * Space
  * Movies
* **Three Difficulty Levels:**
  * **Easy:** 6 tries + first letter revealed automatically as a clue (`10` base points)
  * **Medium:** 6 tries, all letters hidden (`20` base points)
  * **Hard:** 4 tries, all letters hidden (`30` base points)
* **Bonus Scoring:** Earn `+5` extra points for every remaining try left when you win.
* **ASCII Hangman Art:** Dynamically draws the hangman figure with each wrong guess across all difficulty levels.
* **Input Validation:** Handles invalid menu numbers, multi-character entries, non-alphabet inputs, uppercase/lowercase letters, and duplicate guesses.

---

## How to Play

1. Run the compiled program and select **1. Start New Game** from the main menu.
2. Choose a word category (`1–4`) and a difficulty level (`1–3`).
3. Enter one letter (`A–Z`) per turn to guess the hidden word.
4. Uncover all letters before the hangman drawing completes to win the round.

---

## Scoring System

| Action | Points |
| :--- | :---: |
| Win on Easy | +10 |
| Win on Medium | +20 |
| Win on Hard | +30 |
| Each remaining try (on win) | +5 |

---

## Project Structure

```text
Project_Hangman/
├── main.c
├── README.md
├── screenshots/
│   ├── menu.png
│   ├── gameplay.png
│   └── result.png
└── docs/
    └── Project_Hangman_Documentation.docx