#pragma once

#include "Deck.h"
#include "FileWriter.h"
#include <string>

class WarGame {
    Deck deckA_;
    Deck deckB_;
    int round_;
    FileWriter writer_;

    void playRound();

public:
    WarGame(Deck deck, const std::string& outputPath);
    void play();
};
