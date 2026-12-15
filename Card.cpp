#include "Card.h"

using namespace std;

Card::Card(string rank, string suit) {
    this->rank = rank;
    this->suit = suit;
}

string Card::getRank() const {
    return rank;
}

string Card::getSuit() const {
    return suit;
}

int Card::getValue() const {
    if (rank == "A") {
        return 1;
    } else if (rank == "J") {
        return 10;
    } else if (rank == "Q") {
        return 10;
    } else if (rank == "K") {
        return 10;
    } else {
        return stoi(rank);
    }
}

string Card::toString() const {
    string text = rank + " of " + suit;
    return text;
}
