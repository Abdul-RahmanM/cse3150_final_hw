#include "Deck.h"

std::unique_ptr<Card> Deck::draw() {
    if (cards_.empty()) return nullptr;
    auto front = std::move(cards_.front());
    cards_.pop_front();
    return front;
}

void Deck::addToBottom(std::unique_ptr<Card> card) {
    cards_.push_back(std::move(card));
}
