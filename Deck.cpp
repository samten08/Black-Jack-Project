#include "Deck.h"
#include <cstdlib>

using namespace std;

Deck::Deck() {
    string ranks[13] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    string suits[4] = {"Hearts", "Diamonds", "Clubs", "Spades"};

    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 13; r++) {
            Card newCard(ranks[r], suits[s]);
            cards.push_back(newCard);
        }
    }
}

void Deck::prepareDemoPairs() {
    // First four cards alternate between the player and the dealer.
    setDemoCard(1, "A");
    setDemoCard(2, "10");
    setDemoCard(3, "A");
    setDemoCard(4, "9");

    setDemoCard(5, "K");  // first hand
    setDemoCard(6, "7");  // second hand
    setDemoCard(7, "9");  // first hit
    setDemoCard(8, "3");  // second hit
}

void Deck::setDemoCard(int dealNumber, string rank) {
    // The last card in the vector is dealt first.
    int spot = cardsLeft() - dealNumber;
    for (int i = 0; i <= spot; i++) {
        if (cards[i].getRank() == rank) {
            Card temp = cards[i];
            cards[i] = cards[spot];
            cards[spot] = temp;
            return;
        }
    }
}

void Deck::shuffle() {
    for (int i = 0; i < 52; i++) {
        int randomSpot = rand() % 52;
        Card temp = cards[i];
        cards[i] = cards[randomSpot];
        cards[randomSpot] = temp;
    }
}

Card Deck::dealCard() {
    int last = cards.size() - 1;
    Card topCard = cards[last];
    cards.pop_back();
    return topCard;
}

int Deck::cardsLeft() const {
    int count = cards.size();
    return count;
}
