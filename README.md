# 🃏 502 Card Game (C++ Console Game)

A two-player card game for the console, written in C++ for our **Programming Fundamentals** course at **FAST-NUCES Islamabad**.
Play against a friend on the same computer, or against a computer opponent. Each round, players try to empty their hand. Cards left in your hand count as points, and the first player to reach **502 points loses**.

![Your turn](screenshots/04_your_turn.png)

---

## ✨ Features

- **Two modes:** Vs Player (pass-the-laptop screen hides each hand) and Vs Computer
- **Special cards:** 2 (draw 2, stackable), A♠ (draw 5), 8 (skip), Jack (choose the next suit), 7♥ (win the round instantly)
- **Coloured console UI:** playable cards are shown in green, unplayable ones in grey, red suits in red
- **Computer opponent:** plays its most expensive legal card first and picks the suit it holds most of
- **Safe input:** letters, empty input and out-of-range numbers never crash the game
- **Leaderboard:** the top 10 lowest winning totals are saved to `highscores.txt`, kept in sorted order
- **Cross-platform:** runs on Windows and Linux/macOS

---

## 📸 Screenshots

| Main menu | Player setup |
|---|---|
| ![Main menu](screenshots/01_main_menu.png) | ![Player setup](screenshots/03_player_setup.png) |

| Jack demand | Penalty (answer with a 2) |
|---|---|
| ![Jack demand](screenshots/05_jack_demand.png) | ![Penalty](screenshots/06_penalty.png) |

| Pass screen (Vs Player) | Round over |
|---|---|
| ![Pass screen](screenshots/07_pass_screen.png) | ![Round over](screenshots/08_round_over.png) |

| Game over | Leaderboard |
|---|---|
| ![Game over](screenshots/09_game_over.png) | ![Leaderboard](screenshots/10_leaderboard.png) |

---

## 📜 Rules

1. Each player gets 7 cards. Match the top card by **suit** or **value**, or press **0** to draw.
2. **Jack:** can be played on any card; you choose the next suit.
3. **2:** the next player draws 2, unless they answer with another 2 (penalties stack).
4. **A♠:** the next player draws 5, unless they answer with any Ace.
5. **8:** the next player is skipped, unless they answer with an 8.
6. **7♥:** play it and you win the round at once.
7. When a round ends, the cards left in the loser's hand are added to their total.
8. The game ends when a player reaches **502** points. The other player wins.

---

## 🛠️ Build and run

**Windows (MinGW g++)**
```bash
g++ FinalGame.cpp -o FinalGame.exe
FinalGame.exe
```

**Linux / macOS**
```bash
g++ FinalGame.cpp -o FinalGame
./FinalGame
```

---

## 📁 Files

```
502-card-game/
├── FinalGame.cpp                ← the game (play this one)
├── screenshots/                 ← screens from the game
├── Submitted/
│   └── ProjectSubmission.cpp    ← the exact version we submitted
└── Parts/
    ├── STUDENT 1.cpp            ← Student 1's functions
    └── STUDENT 2.cpp            ← Student 2's functions
```

| File | What it is |
|---|---|
| `FinalGame.cpp` | **The full game.** Includes a few small fixes made after submission (see below) |
| `Submitted/ProjectSubmission.cpp` | The exact version we submitted for grading, kept unchanged |
| `Parts/STUDENT 1.cpp` | Student 1: deck and rules (createDeck, shuffleDeck, drawCard, isLegalCard, applyCardEffect, getCardPoints, chooseComputerCard, chooseComputerSuit) |
| `Parts/STUDENT 2.cpp` | Student 2: screens, input and files (readChoice, showInstructions, setupPlayers, showScoreboard, showTopCard, printHand, showLeaderboard, saveWinner) |

**How a card is stored:** each card is one integer from 0 to 51, where `suit = card / 13` and `value = card % 13`.

### Changes after submission (in `FinalGame.cpp`)
- In Vs Player mode, the last move stays visible on the "pass the computer" screen
- A clearer message when "Computer" is chosen as a player name
- Small cleanups (variable names, spelling, using `getSuit()` everywhere)
- Runs on Linux/macOS as well as Windows

---

## 📚 What we practised

- 1D and 2D arrays (`hands[2][52]`, one row per player)
- Pass-by-reference and passing arrays to functions
- Array algorithms: shuffling, shifting left/right, sorted insertion, finding a maximum
- File handling with `ifstream` / `ofstream`
- Input validation by reading lines as strings
- Debugging and testing a larger program as a team

---

## 👥 Team

| Member | Part |
|---|---|
| **Shaheer Yasin** | Student 1: deck and rules |
| **Harib Sameen** | Student 2: screens, input and files, plus `main()` and the `playGame()` integration |

Programming Fundamentals, FAST-NUCES Islamabad, Fall 2026
