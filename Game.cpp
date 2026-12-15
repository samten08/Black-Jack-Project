#include "Game.h"
#include <iostream>

using namespace std;

Game::Game(string playerName) : player(playerName, false), dealer("Dealer", true) {
}

void Game::play() {
    deck.shuffle();
    dealFirstCards();
    playerTurn();

    if (player.isBust() == false) {
        dealerTurn();
    }

    showWinner();
}

void Game::dealFirstCards() {
    player.addCard(deck.dealCard());
    dealer.addCard(deck.dealCard());
    player.addCard(deck.dealCard());
    dealer.addCard(deck.dealCard());
}

void Game::playerTurn() {
    player.showHand();

    bool keepGoing = true;
    while (keepGoing == true) {
        if (player.isBust() == true) {
            cout << "You went over 21. You bust!" << endl;
            keepGoing = false;
        } else if (player.wantsToHit() == true) {
            Card newCard = deck.dealCard();
            player.addCard(newCard);
            player.showHand();
        } else {
            keepGoing = false;
        }
    }
}

void Game::dealerTurn() {
    cout << "Dealer's turn." << endl;
    dealer.showHand();

    while (dealer.wantsToHit() == true) {
        cout << "Dealer hits." << endl;
        Card newCard = deck.dealCard();
        dealer.addCard(newCard);
        dealer.showHand();
    }

    if (dealer.isBust() == true) {
        cout << "Dealer went over 21. Dealer busts!" << endl;
    }
}

void Game::showWinner() {
    int playerTotal = player.getTotal();
    int dealerTotal = dealer.getTotal();

    if (player.isBust() == true) {
        cout << "Dealer wins." << endl;
    } else if (dealer.isBust() == true) {
        cout << "You win!" << endl;
    } else if (playerTotal > dealerTotal) {
        cout << "You win!" << endl;
    } else if (dealerTotal > playerTotal) {
        cout << "Dealer wins." << endl;
    } else {
        cout << "It's a tie." << endl;
    }
}
