# 🎲 DiceGame — 2D Neon Casino Dice Game

> Student project | C++ + SFML 3

---

## 💡 Project Idea

An interactive 2D neon-style casino dice game built in C++ using the SFML 3 library. Players roll a dice, place bets, and try to score as many points as possible without losing all their lives. The game supports two modes: vs Computer and vs Friend on the same PC.

---

## ✅ What Was Implemented

### 🏠 Main Menu
- Play Game button
- Settings button
- Exit button
- Custom background image

### 🎮 Game Mode Selection
- VS Computer — computer places bets automatically
- VS Friend — two players on the same computer
- Back button

### ⚙️ Settings Screen
- Button sound volume slider
- Background music volume slider

### 🎲 Gameplay
- Animated dice roll with shake effect
- 4 bet options: Even / Odd / More than 3 / Less than 4
- Players can change bet before rolling
- Selected bet highlighted in green
- Round counter (5 rounds per game)
- +10 points for correct bet
- -1 life for wrong bet

### ❤️ Lives System
- 3 animated neon hearts per player
- Hearts turn grey when lost

### 🏆 Game Over Screen
- Shows winner or draw
- Final scores for both players
- Play Again button
- Main Menu button

### 🎨 Visual Design
- Fullscreen neon casino style
- Custom background image (background.png)
- Glow effects on buttons and dice
- Neon blue dice dots
- Background grid fallback if no image

### 🔊 Audio
- Button click sound (click.wav)
- Background music with loop (music.wav)
- Volume sliders in Settings

---

## 🛠️ Tech Stack

| Component | Technology |
|-----------|-----------|
| Language | C++ 17 |
| Graphics & Window | SFML 3 |
| Audio | SFML 3 Audio |
| IDE | Visual Studio 2022 |
| Version Control | Git + GitHub |
| Task Management | Trello |

---

## 📁 Project Structure

```
DiceGame/
│
├── src/
│   └── main.cpp
│
├── assets/
│   ├── background.png    # Custom background image
│   ├── click.wav         # Button click sound
│   └─ music.wav         # Background music
│   
└── README.md
```

---

## 🚀 How to Run

### Requirements
- Visual Studio 2022
- SFML 3 linked via Property Pages (include + lib + dll)
- DejaVuSans.ttf in project folder
- Optional: click.wav, music.wav, background.png

### Build Steps
1. Open `DiceGame.sln` in Visual Studio
2. Set configuration to `Debug x64`
3. Press `F5` to build and run
4. Press `Escape` to exit fullscreen

---

## 🎮 How to Play

1. Launch — fullscreen opens automatically
2. Press **PLAY GAME**
3. Choose **VS Computer** or **VS FRIEND**
4. Player 1 clicks a bet: Even / Odd / More > 3 / Less < 4
5. Player 2 does the same (or computer bets automatically)
6. Press **ROLL** — dice animates and result appears
7. Correct bet = **+10 points**, wrong = **-1 life**
8. After 5 rounds or no lives left — Game Over

---

## 📅 Development Timeline

| Day | Tasks |
|-----|-------|
| Day 1 | Project setup, SFML connected, window created |
| Day 2 | README created, pushed to GitHub |
| Day 3 | Basic dice, Roll button, score counter |
| Day 4 | Neon style, glow effects, dice symmetry fix |
| Day 5 | Betting system, lives system with hearts |
| Day 6 | Shake animation, bet highlighting |
| Day 7 | Main menu, mode selection, fullscreen |
| Day 8 | Settings screen, sound sliders, background image |

---

## 👨‍💻 Author

**Name:** *Ihor Nalyvaiko*
**Group:** Kn-11*
**Year:** 2026
