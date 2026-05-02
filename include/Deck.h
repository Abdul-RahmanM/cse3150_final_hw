#pragma once

#include "Card.h"
#include <deque>
#include <memory>
#include <ostream>
#include <utility>
#include <iterator>

class Deck {
    std::deque<std::unique_ptr<Card>> cards_;

public:
    Deck() = default;
    Deck(const Deck&) = delete;
    Deck& operator=(const Deck&) = delete;
    Deck(Deck&&) = default;
    Deck& operator=(Deck&&) = default;

    size_t size() const { return cards_.size(); }
    bool empty() const { return cards_.empty(); }

    auto begin() { return cards_.begin(); }
    auto end() { return cards_.end(); }
    auto begin() const { return cards_.cbegin(); }
    auto end() const { return cards_.cend(); }

    std::unique_ptr<Card> draw();
    void addToBottom(std::unique_ptr<Card> card);

    std::pair<Deck, Deck> split() {
        Deck a, b;
        size_t half = cards_.size() / 2;

        std::move(std::make_move_iterator(cards_.begin()),
                  std::make_move_iterator(cards_.begin() + half),
                  std::back_inserter(a.cards_));

        std::move(std::make_move_iterator(cards_.begin() + half),
                  std::make_move_iterator(cards_.end()),
                  std::back_inserter(b.cards_));

        cards_.clear();
        return {std::move(a), std::move(b)};
    }

    friend std::ostream& operator<<(std::ostream& os, const Deck& deck) {
        bool first = true;
        for (const auto& card : deck) {
            if (!first) os << ", ";
            os << *card;
            first = false;
        }
        return os;
    }
};
