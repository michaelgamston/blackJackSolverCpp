#pragma once
#include <vector>
#include <random>
#include <BlackJackSolverC++/card.h>

class Deck{
    
    private:

        std::vector<Card> m_deck;

        static std::vector<Card> generate_shuffled_deck(std::mt19937& gen);

    public: 

        Deck(std::mt19937& gen);

        std::vector<Card>& get_cards();

         
};