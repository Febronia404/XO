#include "Game.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"
#include <utility>

Game::Game()
    : currentPlayerIndex(0), finished(false), winningSymbol(' ')
{
    start(false, 'X', 'X', 0, "Player 1", "Player 2");
}

int Game::indexOfSymbol(char symbol) const
{
    return players[0]->getSymbol() == symbol ? 0 : 1;
}

void Game::start(bool vsComputer,
                 char humanSymbol,
                 char firstSymbol,
                 int difficulty,
                 const std::string& humanName,
                 const std::string& secondName)
{
    gameBoard.reset();
    finished = false;
    winningSymbol = ' ';

    if (vsComputer) {
        std::unique_ptr<Strategy> computerStrategy;
        if (difficulty == 0)
            computerStrategy.reset(new RandomStrategy());
        else if (difficulty == 1)
            computerStrategy.reset(new MediumStrategy());
        else
            computerStrategy.reset(new MinimaxStrategy());

        if (humanSymbol == 'X') {
            players[0].reset(new HumanPlayer(humanName, 'X'));
            players[1].reset(new ComputerPlayer("Computer", 'O', std::move(computerStrategy)));
        } else {
            players[0].reset(new ComputerPlayer("Computer", 'X', std::move(computerStrategy)));
            players[1].reset(new HumanPlayer(humanName, 'O'));
        }
    } else {
        players[0].reset(new HumanPlayer(humanName, 'X'));
        players[1].reset(new HumanPlayer(secondName, 'O'));
    }

    currentPlayerIndex = indexOfSymbol(firstSymbol);
}

bool Game::makeHumanMove(int cellIndex)
{
    if (finished || isComputerTurn())
        return false;

    players[currentPlayerIndex]->setPendingMove(cellIndex);
    return playTurn();
}

bool Game::makeComputerMove()
{
    if (finished || !isComputerTurn())
        return false;

    return playTurn();
}

bool Game::playTurn()
{
    int move = players[currentPlayerIndex]->chooseMove(gameBoard);

    if (!gameBoard.placeMark(move, players[currentPlayerIndex]->getSymbol()))
        return false;

    updateResult();
    if (!finished)
        currentPlayerIndex = 1 - currentPlayerIndex;

    return true;
}

void Game::updateResult()
{
    winningSymbol = gameBoard.winner();
    if (winningSymbol != ' ' || gameBoard.isDraw())
        finished = true;
}

const Board& Game::getBoard() const { return gameBoard; }
char Game::getCurrentSymbol() const { return players[currentPlayerIndex]->getSymbol(); }
std::string Game::getCurrentPlayerName() const { return players[currentPlayerIndex]->getName(); }
bool Game::isComputerTurn() const { return players[currentPlayerIndex]->isComputer(); }
bool Game::isFinished() const { return finished; }
char Game::getWinner() const { return winningSymbol; }
bool Game::isDraw() const { return finished && winningSymbol == ' '; }
