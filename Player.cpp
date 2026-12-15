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

int Player::getTotal() const {
    int total = 0;
    for (int i = 0; i < cards.size(); i++) {
        total = total + cards[i].getValue();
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
