# XO test results

Real output of the test program on the final tree, not a plan.

## How it was run

- Date: 15 December 2026
- Compiler: g++ 11.4, `-std=c++14 -Wall -Wextra`, zero warnings
- Command: `g++ -std=c++14 -Wall -Wextra tests.cpp Board.cpp Player.cpp HumanPlayer.cpp ComputerPlayer.cpp RandomStrategy.cpp MediumStrategy.cpp MinimaxStrategy.cpp Game.cpp -o XO_Tests`
- Then: `./XO_Tests`
- Result: **20 passed, 0 failed, 1 manual check**

The program does not seed the generator, so it is deterministic: these exact numbers reproduce on any machine that builds it.

## Results

| ID | Check | Expected | Actual | Result |
| --- | --- | --- | --- | --- |
| 1 | X wins across the top row (0,1,2) | winner = X | winner = X | PASS |
| 2 | X wins across the middle row (3,4,5) | winner = X | winner = X | PASS |
| 3 | X wins across the bottom row (6,7,8) | winner = X | winner = X | PASS |
| 4 | X wins down the left column (0,3,6) | winner = X | winner = X | PASS |
| 5 | X wins down the middle column (1,4,7) | winner = X | winner = X | PASS |
| 6 | X wins down the right column (2,5,8) | winner = X | winner = X | PASS |
| 7 | X wins the diagonal (0,4,8) | winner = X | winner = X | PASS |
| 8 | X wins the reverse diagonal (2,4,6) | winner = X | winner = X | PASS |
| 9 | O wins all eight lines | 8/8 lines | 8/8 lines | PASS |
| 10 | Draw with nine marks and no line | winner = none, isDraw = true | winner = none, isDraw = true | PASS |
| 11 | Occupied cell is refused, board unchanged | refused = true, board same = true | refused = true, board same = true | PASS |
| 12 | Easy returns a free cell (3 boards) | free cell each time | free cell each time, cells: 5 5 1 | PASS |
| 13 | Medium blocks at 2, wins at 5 when both are open | block = 2, win = 5 | block = 2, win = 5 | PASS |
| 14 | Hard never loses to random play (200 games) | 0 losses | W 184 / D 16 / L 0 in 200 games | PASS |
| 15 | Reset Scores shows 0 / 0 / 0 again | X: 0  O: 0  Draws: 0 | run the window, play a round, press Reset Scores | MANUAL |
| 16 | Move after the round is finished is refused | refused = true | refused = true | PASS |
| 17 | Human click during the computer's turn is refused | refused = true | refused = true | PASS |
| 18 | Playing as O with X starting: computer first, then human | computer then human | computer first = true, human next = true | PASS |
| 19 | Playing as O with O starting: human first, own name | human, O, Febronia | turn = human, symbol = O, name = Febronia | PASS |
| 20 | Player vs player with O starting begins with player 2 | O, Player 2 | O, Player 2 | PASS |
| 21 | 20 full games against Hard, every move legal | 20/20 legal, no crash | 20/20 games ended legally, computer W 20 / D 0 | PASS |

## Notes on the checks

- **1 to 8** check the eight winning lines for X directly on `Board::winner()`. **9** repeats all eight for O.
- **10** places the nine marks of a real drawn game (X O X / X O O / O X X) and checks `winner()` returns `' '` while `isDraw()` returns true.
- **11** plays cell 4, then clicks it again: the move is refused and all nine cells are compared before and after.
- **12** asks `RandomStrategy` for a move on three different boards and checks the answer is a free cell each time.
- **13** sets up the position where X threatens 0,1,2 and O must block at 2, then the position where O can win at 5 while a block at 2 is also available. The win must win.
- **14** plays 200 games of `MinimaxStrategy` against `RandomStrategy`, alternating colour and who starts: 184 wins, 16 draws, 0 losses. A perfect player cannot be beaten, so 0 losses is the pass condition.
- **15** is the only manual check. The score counters live in `XOGame`, the window, so a console program cannot reach them. Do it once by hand: play a round, press Reset Scores, and the line should read `X: 0  O: 0  Draws: 0`.
- **16 to 21** go beyond your original 15-item plan: a move after the round ends, a click during the computer's turn, the two ways of playing as O, player vs player with O starting, and a full 20-game run against Hard where every move must be legal and every game must end. In that run the human side always plays the lowest free cell on purpose, so Hard wins all 20; the check is about legality and a clean finish, not about the score.

## What this does not cover

The window itself: layout, colours, the message box at the end of a round, and the score line. Those need a person looking at the screen, and the sheet asks for screenshots of a success state and an error state, which still have to be taken.

