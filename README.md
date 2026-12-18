<img src="docs/xo-banner.svg" width="100%" alt="A pixel character throws X and O marks onto a tic-tac-toe board and a row of X lights up as the win" />

*A round plays itself: the marks land one by one and a row of X lights up.*


# XO Tic-Tac-Toe - Qt Widgets / C++

A tic-tac-toe game in C++ and Qt Widgets, with three computer difficulties built on an abstract `Player` hierarchy and the Strategy pattern. Object-Oriented Programming project.

## Screenshots

<img src="xo-win.jpg" width="420">

*X wins a Player vs Player round.*

<img src="xo-midgame.jpg" width="420">

*Mid-game, Player vs Player.*

<img src="xo-draw.jpg" width="420">

*It's a draw against the computer on Hard.*

## Project Structure

- `main.cpp`: starts the Qt application.
- `XOGame.h` / `XOGame.cpp`: the window, the buttons and the score display. No game rules here.
- `Board.h` / `Board.cpp`: board data and win/draw rules.
- `Player.h` / `Player.cpp`: abstract Player base class.
- `HumanPlayer.h` / `HumanPlayer.cpp`: human player.
- `ComputerPlayer.h` / `ComputerPlayer.cpp`: computer player.
- `Strategy.h`: abstract strategy interface.
- `RandomStrategy`: Easy difficulty.
- `MediumStrategy`: tries to win, then blocks the opponent.
- `MinimaxStrategy`: Hard difficulty.
- `Game.h` / `Game.cpp`: controls turns and game rules.
- `XO_TicTacToe.pro`: Qt project file.
- `tests.cpp` / `XO_Tests.pro`: console tests for the model (no Qt needed).

## How to Run

1. Clone or download the repository.
2. Open `XO_TicTacToe.pro` in Qt Creator.
3. Select an installed Qt Desktop kit.
4. Click Build, then Run.

## Tests

`tests.cpp` checks the model (Board, Player, the three strategies, Game) without Qt. Build and run it either way:

- Qt Creator: open `XO_Tests.pro` and press Run.
- Command line:

```
g++ -std=c++14 tests.cpp Board.cpp Player.cpp HumanPlayer.cpp ComputerPlayer.cpp RandomStrategy.cpp MediumStrategy.cpp MinimaxStrategy.cpp Game.cpp -o XO_Tests
```

It prints one line per check and a summary line. `TEST_RESULTS.md` records the expected and actual value for each check. Check 15 (Reset Scores) is a window check, so it is marked manual there.

## OOP Concepts

- **Inheritance:** `HumanPlayer` and `ComputerPlayer` inherit from `Player`.
- **Abstraction:** `Player` and `Strategy` are abstract classes.
- **Polymorphism:** `Game` stores players through `Player` pointers; computer strategies are used through the `Strategy` interface.
- **Encapsulation:** `Board`'s cells are private and changed through `Board` methods.
- **Strategy Pattern:** Easy, Medium, and Hard algorithms are interchangeable.

## Classes and Public Interface

**Board**  
Holds the nine cells. `reset()` clears them, `isEmpty(i)` and `at(i)` read a cell, `placeMark(i, symbol)` writes one and returns false if the cell is taken or the symbol is not X or O, `winner()` returns 'X', 'O' or ' ' and `isDraw()` is true when the board is full with no winner. The cells array is private, so every read and write goes through these methods.

**Player (abstract)**  
Holds name and symbol, with `getSymbol()` and `getName()`. Two pure virtuals, so every player must answer them: `chooseMove(board)` and `isComputer()`. The destructor is virtual, so deleting through a `Player*` destroys the real object. `setPendingMove(index)` is a virtual with an empty body, used only by a human.

**HumanPlayer : Player**  
`isComputer()` returns false. `chooseMove()` returns the cell the window stored with `setPendingMove()`, then clears it so one click cannot be played twice.

**ComputerPlayer : Player**  
Owns its Strategy through a `unique_ptr`. `isComputer()` returns true and `chooseMove()` forwards to `strategy->chooseMove(board, symbol)`. `setStrategy()` swaps the algorithm at runtime.

**Strategy (abstract)**  
One method, `chooseMove(board, computerSymbol)`, returning a cell index or -1 when the board is full.

**RandomStrategy, MediumStrategy, MinimaxStrategy**  
The three difficulties. Random picks any free cell, Medium wins if it can and otherwise blocks, Minimax searches the game tree and never loses.

**Game**  
Owns the `Board` and the two `Player`s through `unique_ptr` and controls turn order. `start(vsComputer, humanSymbol, firstSymbol, difficulty, humanName, secondName)` builds a fresh round. `makeHumanMove(cell)` and `makeComputerMove()` both play one turn through `Player::chooseMove()`. The getters (`getBoard`, `getCurrentSymbol`, `getCurrentPlayerName`, `isComputerTurn`, `isFinished`, `getWinner`, `isDraw`) let the window draw without touching game state.

**XOGame : QMainWindow**  
The window. Reads the settings boxes, calls `game.start()`, forwards button clicks to `game.makeHumanMove()`, asks the computer to move when it is its turn, and keeps the score counters.

## Notes

- In Player vs Computer mode, choose whether you play as X or O.
- First turn can be X or O.
- Scores remain when starting a new round; Reset Scores clears them.
- Changing any setting in Game Settings starts a new round.
- Difficulty and Your symbol only apply in Player vs Computer mode.
