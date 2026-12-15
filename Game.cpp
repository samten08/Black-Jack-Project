#include "Game.h"
#include <iostream>

using namespace std;

Game::Game(string playerName) : player(playerName, false), dealer("Dealer", true) {
}

bool Game::askYesNo(string question) {
    string answer;
    cout << question << " (y/n): ";
    while (cin >> answer) {
        if (answer == "y" || answer == "Y") {
            return true;
        }
        if (answer == "n" || answer == "N") {
            return false;
        }
        cout << "Please enter y or n: ";
    }
    return false;
}

int Game::getBet() {
    int amount;
    cout << "How many chips do you want to bet? ";

    while (true) {
        cin >> amount;
        if (cin.fail()) {
            if (cin.eof() || cin.bad()) {
                return 0;
            }
            cin.clear();
            amount = 0;
        }

        string extra;
        getline(cin, extra);
        for (char letter : extra) {
            if (letter != ' ' && letter != '\t') {
                amount = 0;
            }
        }

        if (amount >= 1 && amount <= chips) {
            return amount;
        }
        cout << "Enter a whole number from 1 to " << chips << ": ";
    }
}

void Game::play() {
    cout << "You have " << chips << " chips." << endl;
    while (chips > 0) {
        bet = getBet();
        if (bet == 0) {
            return;
        }

        playRound();
        cout << "Chips left: " << chips << endl;
        if (chips == 0) {
            cout << "You ran out of chips. Game over!" << endl;
            return;
        }
        if (!askYesNo("Play again?")) {
            return;
        }
    }
}

void Game::playRound() {
    player.clearHand();
    dealer.clearHand();
    deck = Deck();

    if (askYesNo("Do you want to play DemoPairs?")) {
        cout << "DemoPairs: preset cards for a split Aces demo." << endl;
        deck.prepareDemoPairs();
    } else {
        deck.shuffle();
    }
    dealFirstCards();
    player.showHand();

    bool split = false;
    if (player.canSplit()) {
        if (bet <= chips / 2) {
            cout << "Each hand costs " << bet << " chips." << endl;
            split = askYesNo("Split this pair?");
        } else {
            cout << "Not enough chips for a second bet." << endl;
        }
    }

    if (split) {
        Player secondHand(player.getName(), false);
        player.splitHand(secondHand);
        player.addCard(deck.dealCard());
        secondHand.addCard(deck.dealCard());

        cout << "Hand 1" << endl;
        player.showHand();
        playerTurn(player);
        cout << "Hand 2" << endl;
        secondHand.showHand();
        playerTurn(secondHand);

        if (!player.isBust() || !secondHand.isBust()) {
            dealerTurn();
        }

        cout << "Hand 1: ";
        showWinner(player.getTotal());
        cout << "Hand 2: ";
        showWinner(secondHand.getTotal());
    } else {
        playerTurn(player);
        if (!player.isBust()) {
            dealerTurn();
        }
        showWinner(player.getTotal());
    }
}

void Game::dealFirstCards() {
    player.addCard(deck.dealCard());
    dealer.addCard(deck.dealCard());
    player.addCard(deck.dealCard());
    dealer.addCard(deck.dealCard());
}

void Game::playerTurn(Player& hand) {
    bool keepGoing = true;
    while (keepGoing == true) {
        if (hand.isBust() == true) {
            cout << "You went over 21. You bust!" << endl;
            keepGoing = false;
        } else if (hand.wantsToHit() == true) {
            Card newCard = deck.dealCard();
            hand.addCard(newCard);
            hand.showHand();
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

void Game::showWinner(int playerTotal) {
    int dealerTotal = dealer.getTotal();

    if (playerTotal > 21 || (dealerTotal <= 21 && dealerTotal > playerTotal)) {
        chips -= bet;
        cout << "You lost " << bet << " chips." << endl;
    } else if (dealerTotal > 21 || playerTotal > dealerTotal) {
        chips += bet;
        cout << "You won " << bet << " chips!" << endl;
    } else {
        cout << "It's a tie. You keep your bet." << endl;
    }
}
