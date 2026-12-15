#include "Player.h"
#include <iostream>

using namespace std;

Player::Player(string name, bool isDealer) {
    this->name = name;
    this->isDealer = isDealer;
}

string Player::getName() const {
    return name;
}

void Player::addCard(Card card) {
    cards.push_back(card);
}

bool Player::canSplit() const {
    if (cards.size() != 2) {
        return false;
    }

    string firstRank = cards[0].getRank();
    string secondRank = cards[1].getRank();
    return firstRank == secondRank;
}

void Player::splitHand(Player& secondHand) {
    if (canSplit()) {
        secondHand.addCard(cards[1]);  // Move the second card to the new hand.
        cards.pop_back();
    }
}

int Player::getTotal() const {
    int total = 0;
    bool hasAce = false;
    for (int i = 0; i < cards.size(); i++) {
        total = total + cards[i].getValue();
        if (cards[i].getRank() == "A") {
            hasAce = true;
        }
    }

    // Each Ace starts at 1. Count one as 11 if it fits.
    if (hasAce && total + 10 <= 21) {
        total += 10;
    }
    return total;
}

bool Player::isBust() const {
    if (getTotal() > 21) {
        return true;
    } else {
        return false;
    }
}

bool Player::wantsToHit() {
    if (isDealer == true) {
        if (getTotal() < 17) {
            return true;
        } else {
            return false;
        }
    }

    string answer;
    cout << "Do you want to hit or stand? (h/s): ";
    cin >> answer;

    if (answer == "h") {
        return true;
    } else {
        return false;
    }
}

void Player::showHand() const {
    cout << name << "'s cards:" << endl;
    for (int i = 0; i < cards.size(); i++) {
        cout << "  " << cards[i].toString() << endl;
    }
    cout << "Total: " << getTotal() << endl;
    cout << endl;
}

void Player::clearHand() {
    cards.clear();
}
