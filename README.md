# 🎲 Ludo Game Simulation in C

A console-based implementation of the classic **Ludo board game** written in **C**.  
This project simulates the full gameplay including dice rolling, piece movement, player turns, capturing opponents, safe zones, and special **Mystery Cell events**.

The program demonstrates core programming concepts such as **arrays, structures, game logic, randomization, and turn-based simulation**.

---

## 🚀 Features

- 🎲 Random dice rolling system
- 👥 4 players (Yellow, Blue, Red, Green)
- ♟ Each player has 4 pieces
- 🔁 Clockwise and Counter-Clockwise movement
- 🛡 Safe zones and home path logic
- ⚔ Piece capturing mechanism
- 🏁 Win condition detection and ranking system
- ❓ Mystery Cell system with random effects
- 📊 Board state display after each turn
- 🔄 Extra turn when rolling a **6**
- ⛔ Blocking logic for stacked pieces

---

## ❓ Mystery Cell System

A **Mystery Cell** randomly appears on the board after several rounds and remains for a limited number of turns. When a piece lands on it, one of the following random effects occurs:

- **Bhawana** – Piece teleports and becomes **energized** or **sick**
- **Kotuwa** – Piece teleports to Kotuwa location
- **Pita Kotuwa** – Changes movement direction
- **Color X** – Teleports to player's starting point
- **Approach Cell** – Teleports near the home path

These events add randomness and strategy to the gameplay.

---

## 🧠 Game Logic Overview

The game follows standard Ludo mechanics:

1. Players roll dice to determine movement.
2. A piece can enter the board when a **6** is rolled.
3. Pieces move around the board based on dice values.
4. Landing on an opponent's piece sends it back to base.
5. Pieces entering the **safe zone** cannot be captured.
6. A player wins when all 4 pieces reach **Home**.

The system automatically tracks:

- piece positions
- player turns
- safe zone entry
- captures
- rankings

---

## 🏗 Project Structure

```
.
├── main.c
├── gamelogic.c
├── gamelogic.h
├── types.h
└── README.md
```

### Important Components

| File | Description |
|-----|-------------|
| `gamelogic.c` | Core game logic and movement rules |
| `gamelogic.h` | Function declarations |
| `types.h` | Structure definitions for players, pieces, and mystery cells |
| `main.c` | Game initialization and execution |

---

## ⚙️ Compilation & Execution

### Compile

```bash
gcc main.c gamelogic.c -o ludo
```

### Run

```bash
./ludo
```

---

## 🧩 Data Structures Used

The program uses several structures to manage the game:

- **Player**
- **Pieces**
- **Color**
- **MysteryCell**

Example:

```c
typedef struct {
    int pieces[4];
    bool safeZonePieces[4];
    bool winPieces[4];
    int safeZonePositions[4];
} Player;
```

---

## 📸 Sample Gameplay Output

```
YELLOW rolls 6
Player YELLOW chooses piece 1 to move.
YELLOW moves piece from L2 to L8.

BLUE rolls 4
BLUE moves piece from L12 to L16.

Mystery cell has spawned in location L20.
RED lands on a mystery cell and is teleported to Kotuwa.
```

---

## 🎯 Learning Objectives

This project demonstrates:

- Game simulation using **C programming**
- Struct-based **data modeling**
- Randomized events using `rand()`
- Implementation of **turn-based algorithms**
- Complex **game rule handling**

---

## 👨‍💻 Author

Developed as part of a **Data Structures / Programming assignment** to simulate the Ludo board game using C.

---

## 📜 License

This project is intended for **educational purposes**.
