#ifndef DECK_H
#define DECK_H

#include <string>
#include <vector>
#include "Card.h"

// The 52 cards.
class Deck {
private:
    std::vector<Card> cards;
    void setDemoCard(int dealNumber, std::string rank);

public:
    Deck();                  // makes 52 cards

    void prepareDemoPairs();
    void shuffle();
    Card dealCard();         // takes the top card
    int cardsLeft() const;
};

#endif
