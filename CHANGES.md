# Changes to the XO project

Every edit below was applied to your original files. Each entry says what changed and why, in a form you can repeat out loud if you are asked about it.

## 1. XOGame.cpp: the settings boxes start in the right state

**What:** `settingsChanged()` is now called at the end of `buildInterface()`, and the constructor calls `refreshScores()` instead of `startRound()`.
**Why:** `settingsChanged()` is the function that enables and disables the Difficulty, Your symbol and Player 2 name boxes, and it only ever ran when a combo changed, so the first screen showed every box enabled in Player vs Player mode. One call at build time fixes the first screen. It already calls `startRound()`, so the constructor no longer needs to.

## 2. XOGame.cpp: the score line is filled at launch

**What:** `refreshScores()` is called once in the constructor.
**Why:** `scoreLabel` is created empty and only filled inside `finishRound()`, so the line stayed blank until someone won a round. One call draws X: 0 O: 0 Draws: 0 from the first frame.

## 3. main.cpp: the random generator is seeded

**What:** added `#include <cstdlib>` and `#include <ctime>`, and `std::srand(static_cast<unsigned>(std::time(nullptr)));` before the window is created.
**Why:** `std::rand()` starts from a seed of 1, so Easy played the same game on every launch; I ran the old build twice and it opened on cell 2 both times. Seeding once per run makes it actually random.

## 4. Player.h, HumanPlayer.h, HumanPlayer.cpp: the human's click goes through chooseMove

**What:** `Player` gained `virtual void setPendingMove(int index)` with an empty body. `HumanPlayer` stores the cell in a `pendingMove` member, overrides `setPendingMove`, and `chooseMove` returns that cell and resets it to -1.
**Why:** `HumanPlayer::chooseMove` was a stub that returned -1 and was never called, because `Game::makeHumanMove` put the mark on the board itself. Now the click is stored in the player and comes back through the same virtual the computer uses, so polymorphism covers both players and the stub is real code. Resetting to -1 stops one click being played twice.

## 5. Game.h, Game.cpp: one turn function for both players

**What:** added a private `bool playTurn()`. `makeHumanMove()` stores the click and calls it, `makeComputerMove()` calls it, and `playTurn()` asks the current player for a move, places it, updates the result and switches turns.
**Why:** the mark is now placed in exactly one place. A rule change cannot be applied to one player and forgotten for the other.

## 6. Game.cpp: start() builds each player once

**What:** the strategy is chosen once into a local `unique_ptr`, then the two players are created once in the right order. The old create-then-replace block, the strategy ternary written twice, the `otherSymbol` variable and the two ternaries that always returned the same value are gone.
**Why:** the old version created a `HumanPlayer` and a `ComputerPlayer`, threw them away when the human picked O, and repeated the same strategy choice in a second copy. The new version reads as "build the two players, then decide who starts", which is exactly what a doctor would ask you to walk through.

## 7. Includes

**What:** `Game.h` includes `<string>`; `ComputerPlayer.cpp` includes `<utility>`.
**Why:** `Game.h` uses `std::string` in `start()` and only compiled because `Player.h` happened to include it. `ComputerPlayer.cpp` calls `std::move`, which lives in `<utility>`. A file should include what it uses. `Game.cpp` keeps its `<utility>` include, because `start()` now really does use `std::move` there.

## 8. tests.cpp and XO_Tests.pro (new)

**What:** a console program that runs 21 checks on the model without Qt, and a separate `.pro` that builds it as its own console target so it does not collide with `main.cpp`.
**Why:** the test plan was a list with nothing showing it had ever been run. Now the plan has a program that runs it.

## 9. TEST_RESULTS.md (new)

**What:** the real output of the final run, 20 passed, 0 failed, 1 manual check, with the expected and actual value for each check and a note on the manual one.
**Why:** the sheet asks for test cases. This is the evidence, and the numbers come from an actual run, not from a promise.

## 10. README.txt

**What:** the "GUI only" line is corrected, the tests are listed in the project structure with a TESTS section on how to build and run them, a CLASSES AND PUBLIC INTERFACE section documents every class, and a note says that changing a setting starts a new round.
**Why:** the sheet asks for a README covering build and run plus the API. The old line was also wrong: XOGame keeps the score counters as well as drawing the window.

## 11. XOGame.cpp: a refused move now reports why in the status line

**What:** a refused move now reports why in the status line (occupied cell, or the round is over), so the error state can be seen and screenshotted; occupied cells are no longer disabled during the human turn.
**Why:** the refusal is now handled where the player can see it.

## Not changed

- `XO_TicTacToe.pro`, the three strategy implementations, the Board rules and the window layout. They were correct.
- `UML_and_Test_Plan.txt`. It is still a text tree, not a class diagram. Two things are still open from the review: the sheet asks for a UML class diagram, so it has to be drawn (draw.io, or by hand and photographed), and the success and error screenshots have to be taken on your own machine. The window now shows an error message for a refused move (see 11), so the error screenshot can be taken.
