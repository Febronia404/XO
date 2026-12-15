// Console tests for the XO model (Board, Player, the strategies, Game).
// No Qt needed: this builds against the logic files only.
// Run it and compare with TEST_RESULTS.md.

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "Board.h"
#include "Game.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"

static int passed = 0;
static int failed = 0;
static int manual = 0;

static std::string symbolText(char c)
{
    if (c == ' ')
        return "none";
    return std::string(1, c);
}

static void check(int id, const std::string& name, const std::string& expected,
                  const std::string& actual, bool ok)
{
    printf("%d | %s | %s | %s | %s\n", id, name.c_str(), expected.c_str(),
           actual.c_str(), ok ? "PASS" : "FAIL");
    if (ok)
        ++passed;
    else
        ++failed;
}

static void manualCheck(int id, const std::string& name, const std::string& expected,
                        const std::string& actual)
{
    printf("%d | %s | %s | %s | MANUAL\n", id, name.c_str(), expected.c_str(), actual.c_str());
    ++manual;
}

// Plays the three cells and reports whether that line wins for the symbol.
static bool lineWins(char symbol, int a, int b, int c)
{
    Board board;
    board.placeMark(a, symbol);
    board.placeMark(b, symbol);
    board.placeMark(c, symbol);
    return board.winner() == symbol;
}

static bool boardUnchanged(const Board& a, const Board& b)
{
    for (int i = 0; i < 9; ++i) {
        if (a.at(i) != b.at(i))
            return false;
    }
    return true;
}

int main()
{
    printf("XO model tests\n\n");
    printf("ID | Check | Expected | Actual | Result\n");

    // 1-8: every winning line for X
    check(1, "X wins across the top row (0,1,2)", "winner = X",
          "winner = " + symbolText(lineWins('X', 0, 1, 2) ? 'X' : ' '), lineWins('X', 0, 1, 2));
    check(2, "X wins across the middle row (3,4,5)", "winner = X",
          "winner = " + symbolText(lineWins('X', 3, 4, 5) ? 'X' : ' '), lineWins('X', 3, 4, 5));
    check(3, "X wins across the bottom row (6,7,8)", "winner = X",
          "winner = " + symbolText(lineWins('X', 6, 7, 8) ? 'X' : ' '), lineWins('X', 6, 7, 8));
    check(4, "X wins down the left column (0,3,6)", "winner = X",
          "winner = " + symbolText(lineWins('X', 0, 3, 6) ? 'X' : ' '), lineWins('X', 0, 3, 6));
    check(5, "X wins down the middle column (1,4,7)", "winner = X",
          "winner = " + symbolText(lineWins('X', 1, 4, 7) ? 'X' : ' '), lineWins('X', 1, 4, 7));
    check(6, "X wins down the right column (2,5,8)", "winner = X",
          "winner = " + symbolText(lineWins('X', 2, 5, 8) ? 'X' : ' '), lineWins('X', 2, 5, 8));
    check(7, "X wins the diagonal (0,4,8)", "winner = X",
          "winner = " + symbolText(lineWins('X', 0, 4, 8) ? 'X' : ' '), lineWins('X', 0, 4, 8));
    check(8, "X wins the reverse diagonal (2,4,6)", "winner = X",
          "winner = " + symbolText(lineWins('X', 2, 4, 6) ? 'X' : ' '), lineWins('X', 2, 4, 6));

    // 9: the same eight lines for O
    {
        const int lines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
            {0, 4, 8}, {2, 4, 6}
        };
        int won = 0;
        for (int i = 0; i < 8; ++i) {
            if (lineWins('O', lines[i][0], lines[i][1], lines[i][2]))
                ++won;
        }
        char text[16];
        snprintf(text, sizeof(text), "%d/8 lines", won);
        check(9, "O wins all eight lines", "8/8 lines", text, won == 8);
    }

    // 10: a draw
    {
        Board board;
        const char symbols[9] = {'X', 'O', 'X', 'X', 'O', 'O', 'O', 'X', 'X'};
        for (int i = 0; i < 9; ++i)
            board.placeMark(i, symbols[i]);

        bool draw = (board.winner() == ' ' && board.isDraw());
        check(10, "Draw with nine marks and no line", "winner = none, isDraw = true",
              "winner = " + symbolText(board.winner()) + ", isDraw = " +
              (board.isDraw() ? "true" : "false"), draw);
    }

    // 11: clicking an occupied cell changes nothing
    {
        Game game;
        game.start(false, 'X', 'X', 0, "Player 1", "Player 2");
        game.makeHumanMove(4);

        Board before = game.getBoard();
        bool accepted = game.makeHumanMove(4);
        bool same = boardUnchanged(before, game.getBoard());

        check(11, "Occupied cell is refused, board unchanged", "refused = true, board same = true",
              std::string("refused = ") + (accepted ? "false" : "true") +
              ", board same = " + (same ? "true" : "false"), !accepted && same);
    }

    // 12: the easy strategy always picks a free cell
    {
        RandomStrategy easy;
        bool allFree = true;
        std::string detail;

        for (int round = 0; round < 3; ++round) {
            Board board;
            for (int i = 0; i < 9; ++i) {
                if (i % 2 == 0 || i == 3)
                    board.placeMark(i, (i % 2 == 0) ? 'X' : 'O');
            }
            int move = easy.chooseMove(board, 'O');
            if (move < 0 || !board.isEmpty(move))
                allFree = false;
            char text[8];
            snprintf(text, sizeof(text), " %d", move);
            detail += text;
        }

        check(12, "Easy returns a free cell (3 boards)", "free cell each time",
              "free cell each time, cells:" + detail, allFree);
    }

    // 13: medium wins when it can, otherwise blocks
    {
        MediumStrategy medium;

        Board block;
        block.placeMark(0, 'X');
        block.placeMark(1, 'X');
        block.placeMark(4, 'O');
        block.placeMark(8, 'O');
        int blocked = medium.chooseMove(block, 'O');

        Board win;
        win.placeMark(0, 'X');
        win.placeMark(1, 'X');
        win.placeMark(3, 'O');
        win.placeMark(4, 'O');
        int winning = medium.chooseMove(win, 'O');

        check(13, "Medium blocks at 2, wins at 5 when both are open", "block = 2, win = 5",
              "block = " + std::to_string(blocked) + ", win = " + std::to_string(winning),
              blocked == 2 && winning == 5);
    }

    // 14: minimax never loses against random play
    {
        int wins = 0;
        int draws = 0;
        int losses = 0;

        for (int g = 0; g < 200; ++g) {
            Board board;
            char mine = (g % 2) ? 'O' : 'X';
            char theirs = (mine == 'X') ? 'O' : 'X';
            char turn = (g % 4 < 2) ? mine : theirs;
            int moves = 0;

            while (board.winner() == ' ' && !board.isDraw() && moves < 9) {
                if (turn == mine) {
                    MinimaxStrategy hard;
                    int move = hard.chooseMove(board, mine);
                    if (!board.placeMark(move, mine))
                        break;
                } else {
                    RandomStrategy easy;
                    int move = easy.chooseMove(board, theirs);
                    if (!board.placeMark(move, theirs))
                        break;
                }
                turn = (turn == 'X') ? 'O' : 'X';
                ++moves;
            }

            char winner = board.winner();
            if (winner == mine)
                ++wins;
            else if (winner == ' ')
                ++draws;
            else
                ++losses;
        }

        char text[64];
        snprintf(text, sizeof(text), "W %d / D %d / L %d in 200 games", wins, draws, losses);
        check(14, "Hard never loses to random play (200 games)", "0 losses", text, losses == 0);
    }

    // 15: the score line is a GUI check, so it is listed for a manual run
    manualCheck(15, "Reset Scores shows 0 / 0 / 0 again", "X: 0  O: 0  Draws: 0",
                "run the window, play a round, press Reset Scores");

    // 16: no move after the round is finished
    {
        Game game;
        game.start(false, 'X', 'X', 0, "Player 1", "Player 2");
        const int moves[5] = {0, 3, 1, 4, 2};
        for (int i = 0; i < 5; ++i)
            game.makeHumanMove(moves[i]);

        bool accepted = game.makeHumanMove(5);
        check(16, "Move after the round is finished is refused", "refused = true",
              std::string("refused = ") + (accepted ? "false" : "true"), !accepted);
    }

    // 17: the human cannot click during the computer's turn
    {
        Game game;
        game.start(true, 'O', 'X', 2, "Febronia", "Player 2");
        bool accepted = game.makeHumanMove(0);
        check(17, "Human click during the computer's turn is refused", "refused = true",
              std::string("refused = ") + (accepted ? "false" : "true"), !accepted);
    }

    // 18: playing as O, X starts, so the computer moves first
    {
        Game game;
        game.start(true, 'O', 'X', 2, "Febronia", "Player 2");
        bool computerFirst = game.isComputerTurn() && game.getCurrentSymbol() == 'X';
        game.makeComputerMove();
        bool humanNext = !game.isComputerTurn() && game.getCurrentSymbol() == 'O';

        check(18, "Playing as O with X starting: computer first, then human", "computer then human",
              std::string("computer first = ") + (computerFirst ? "true" : "false") +
              ", human next = " + (humanNext ? "true" : "false"), computerFirst && humanNext);
    }

    // 19: playing as O, O starts, so the human moves first
    {
        Game game;
        game.start(true, 'O', 'O', 2, "Febronia", "Player 2");
        bool humanFirst = !game.isComputerTurn() && game.getCurrentSymbol() == 'O' &&
                          game.getCurrentPlayerName() == "Febronia";
        check(19, "Playing as O with O starting: human first, own name", "human, O, Febronia",
              std::string("turn = ") + (game.isComputerTurn() ? "computer" : "human") +
              ", symbol = " + symbolText(game.getCurrentSymbol()) +
              ", name = " + game.getCurrentPlayerName(), humanFirst);
    }

    // 20: player vs player with O starting begins with player 2
    {
        Game game;
        game.start(false, 'X', 'O', 0, "Player 1", "Player 2");
        bool playerTwo = game.getCurrentSymbol() == 'O' && game.getCurrentPlayerName() == "Player 2";
        check(20, "Player vs player with O starting begins with player 2", "O, Player 2",
              symbolText(game.getCurrentSymbol()) + ", " + game.getCurrentPlayerName(), playerTwo);
    }

    // 21: a full game against Hard ends legally, every computer move on a free cell
    {
        int games = 20;
        int computerWins = 0;
        int draws = 0;
        bool legal = true;

        for (int g = 0; g < games; ++g) {
            Game game;
            game.start(true, 'X', 'O', 2, "Febronia", "Player 2");
            int moves = 0;

            while (!game.isFinished() && moves < 9) {
                bool ok = false;
                if (game.isComputerTurn()) {
                    ok = game.makeComputerMove();
                } else {
                    int cell = -1;
                    for (int i = 0; i < 9; ++i) {
                        if (game.getBoard().isEmpty(i)) {
                            cell = i;
                            break;
                        }
                    }
                    ok = game.makeHumanMove(cell);
                }
                if (!ok) {
                    legal = false;
                    break;
                }
                ++moves;
            }

            if (!game.isFinished())
                legal = false;
            if (game.getWinner() == 'O')
                ++computerWins;
            else if (game.getWinner() == ' ')
                ++draws;
        }

        char text[64];
        snprintf(text, sizeof(text), "%d/%d games ended legally, computer W %d / D %d",
                 legal ? games : 0, games, computerWins, draws);
        check(21, "20 full games against Hard, every move legal", "20/20 legal, no crash", text, legal);
    }

    printf("\nRESULT: %d passed, %d failed, %d manual\n", passed, failed, manual);
    return failed == 0 ? 0 : 1;
}
