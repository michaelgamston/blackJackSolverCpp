#include <vector>
#include <array>
#include <string>
#include <utility> // for std::pair
#include <random>
#include <algorithm>
#include <BlackJackSolverC++/deck.h>
#include <BlackJackSolverC++/card.h>

Deck::Deck(std::mt19937& gen) : m_deck(generate_shuffled_deck(gen)){}

std::vector<Card> Deck::generate_shuffled_deck(std::mt19937& gen){

    std::vector<Card> deck;
    deck.reserve(52);

    static const std::array<std::string, 4> suits{{"Diamonds", "Hearts", "Clubs", "Spades"}};  
    static const std::array<std::pair<std::string, int>, 13> card_type_values{{{"2",2}, {"3",3}, {"4",4}, {"5",5}, {"6",6}, {"7",7}, {"8",8}, {"9",9}, {"10",10}, {"Jack",10}, {"Queen",10}, {"King",10}, {"Ace",11}}};


    for(const std::string& suit : suits){
        for (const auto& [type, value] : card_type_values){
            deck.emplace_back(suit, type, value);
        }
    }

    std::shuffle(deck.begin(), deck.end(), gen);

    return deck;
}

std::vector<Card>& Deck::get_cards(){
    return m_deck;
}




