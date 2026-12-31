# Igisoro

A C++ implementation of **Igisoro**, a traditional Rwandan board game.

The project aims to model the game's board, movement mechanics, and rules before developing a complete playable version.

## Project Status

**Current version:** 0.1 — Basic Board and Sowing

Implemented:
- 4 × 8 game board.
- Initial board configuration.
- Player-specific movement paths.
- Board position lookup.
- Basic bead pickup and sowing.
- Last-hole identification after sowing.

Planned:
- Relay sowing.
- Capturing mechanics.
- Turn management.
- Win-condition detection.
- Complete playable game.

## 1. Board Representation

The game board consists of four rows and eight columns.

Each player controls two rows:

| Player | Board rows (C++ indices) |
|---|---|
| Player 1 | 0 and 1 |
| Player 2 | 2 and 3 |

The board is represented using a two-dimensional vector:

```cpp
using vvi = vector<vector<int>>;
```

Each element represents the number of beads in a particular hole.

### Initial Board

```text
0 0 0 0 0 0 0 0
4 4 4 4 4 4 4 4
4 4 4 4 4 4 4 4
0 0 0 0 0 0 0 0
```

## 2. Player Movement Paths

Each player has a movement path consisting of 16 positions.

A board position is represented by a pair of coordinates:

```cpp
using Pos = pair<int, int>;
```

The `getPlayerPath(int player)` function generates the movement sequence for the selected player.

The path follows the same player-relative direction for both players, accounting for their opposite board orientations.

Instead of manually calculating the next row and column, the program uses the path to determine the next hole.

## 3. Position Lookup

The `findPosition()` function searches the player's movement path for a selected board position.

```cpp
int findPosition(const vector<Pos>& path, Pos selected);
```

It returns the index of the selected position in the path, or `-1` if the position isn't found.

This allows movement to be handled using path indices rather than separate row and column calculations.

## 4. Basic Sowing

The current `move()` function performs ordinary sowing.

Its process is:

1. Identify the player based on the selected row.
2. Retrieve that player's movement path.
3. Find the selected hole's position in the path.
4. Pick up all beads from the selected hole.
5. Move through the path, distributing one bead into each successive hole.
6. Identify the last hole that received a bead.
7. Inspect the number of beads in that hole.

The path wraps around using the modulo operator:

```cpp
currentIndex = (currentIndex + 1) % playerPath.size();
```

This ensures that movement continues from the beginning of the path after reaching its final position.

**Important:** Relay sowing is not yet implemented. The current function only performs one round of ordinary sowing and identifies the final hole.

## 5. Development Environment

### Requirements

- C++ compiler supporting C++17.
- GCC / G++ recommended.
- Windows PowerShell or another terminal.

### Verify compiler installation

```powershell
g++ --version
```

### Compile

From the `src` directory:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main
```

### Run

```powershell
.\main.exe
```

## 6. Project Structure

igisoro/
│
├── include/
│   ├── board.h
│   ├── player.h
│   └── movement.h
│
├── src/
│   ├── main.cpp
│   ├── board.cpp
│   ├── player.cpp
│   └── movement.cpp
│
├── tests/
│
├── docs/
│   └── game-rules.md
│
├── .gitignore
├── Makefile
└── README.md
```

## 7. Development Roadmap

- [x] Initialize game board.
- [x] Display board state.
- [x] Define player movement paths.
- [x] Implement position lookup.
- [x] Implement ordinary sowing.
- [ ] Implement relay sowing.
- [ ] Add move validation.
- [ ] Implement capturing mechanics.
- [ ] Implement turn management.
- [ ] Implement win conditions.
- [ ] Build a complete playable game.

---

This project is being developed incrementally, with an emphasis on understanding and correctly implementing the underlying game mechanics before adding more complex features.