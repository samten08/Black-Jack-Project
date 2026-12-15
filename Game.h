#ifndef GAME_H
#define GAME_H

#include <string>
#include "Deck.h"
#include "Player.h"

// Runs the game and keeps track of chips.
class Game {
private:
    Deck deck;
    Player player;
    Player dealer;
    int chips = 100;
    int bet = 0;

    int getBet();
    void playRound();
    bool askYesNo(std::string question);

public:
    Game(std::string playerName);

    void play();
    void dealFirstCards();  // 2 cards each
    void playerTurn(Player& hand);
    void dealerTurn();
    void showWinner(int playerTotal);
};

#endif
