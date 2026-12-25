# Grid Runners

A turn-based board game for four players, written in C++ with CMUgraphics as a university Object-Oriented Programming team project. Build a board in Design Mode, then race to cell 99 in Play Mode.

![A board in Design Mode, with elevators and program cards](docs/screenshot.png)

## Features

- **Design Mode:** add elevators and program cards, copy, cut, paste and delete them, and save or load boards as text files.
- **Play Mode:** roll the dice or pay to choose your move, and start a new game at any time.
- **Board:** 9 x 11 grid with cells numbered 1 to 99.

## How to play

All four players start on cell 1 with 100 coins and take turns.

- **Roll** a random number from 1 to 6, or **choose** your number for 5 coins per step.
- Every fourth turn you don't move. Instead you earn 10 times your dice number in coins.
- Once a player reaches cell 99, the round is finished. Among players who reached it, the most coins wins, and fewer steps breaks a tie.

### Elevators

Landing on an elevator takes you to one of its connected elevators, chosen at random. If it would take you down and you have at least 20 coins, you can pay 20 to stay.

### Program cards

| Card | Effect |
|------|--------|
| 1 | Lose a set number of coins |
| 2 | Gain a set number of coins |
| 3 | Miss your next two turns |
| 4 | Roll again and move immediately |
| 5 | Move forward a set number of cells |
| 6 | Move backward a set number of cells |
| 7 | Swap places with the next player |

The amounts for cards 1, 2, 5 and 6 are set when the card is placed.

### Board rules

- Cards and elevators can't go on cell 1 or cell 99, or share a cell.
- Elevators can't go in the bottom or top row.
- Each elevator you add can have 1 to 4 targets.

## Running the game

Requirements: Windows and Visual Studio with the C++ desktop tools. The project uses the v145 toolset (Visual Studio 2026).

1. Clone or download this repository.
2. Open `PT-Project.sln`.
3. Select the `x86` platform.
4. Press `F5`.

## Project structure

| Folder | Contents |
|--------|----------|
| `ApplicationManager/` | Reads the user's choice and runs the matching action |
| `Actions/` | One class per user action |
| `Cards/` | Abstract `Card` class and the seven cards |
| `GameObjects/` | `GameObject` base class and `Elevator` |
| `Grid/` | Board and cells |
| `Player/` | Player state and movement |
| `GUIClasses/` | Input, output and cell positions |
| `CMUgraphicsLib/` | Graphics library |

## Design

Cards and elevators inherit from `GameObject` and override `Draw`, `Apply`, `Save` and `Load`, so a cell can hold either one. Each user command is its own `Action` subclass.

## Team

| Member | Work |
|--------|------|
| Hamza Hassan | Adding elevators and cards, cards 1, 2, 3, 4 and 7, bug fixes |
| Basel Gamal | Save and load, new game, dice actions, copy, cut and paste, bug fixes |
| Omar Mohamed | Player movement, elevator object, deleting objects, cards 5 and 6, mode switching, bug fixes |
