#include <gtest/gtest.h>
#include <vector>
#include <utility> 
#include <set>
#include <random>
#include <BlackJackSolverC++/deck.h>
#include <BlackJackSolverC++/card.h>

//test generate_shuffled_deck returns a vector of the correct size and contents
// also tests if get_cards returns the deck
TEST(Deck, GenerateFullDeck){

    std::mt19937 gen{42};
    std::set<std::pair<std::string, std::string>> unique_deck_of_cards;
    
    Deck deck_class(gen);
    const std::vector<Card>& created_deck_of_cards = deck_class.get_cards();

    int card_counter = 0;
    for (const Card& card : created_deck_of_cards){
        unique_deck_of_cards.emplace(card.get_suit(), card.get_type());
        card_counter++;
    }

    size_t size = 52;
    EXPECT_EQ(unique_deck_of_cards.size(), size);
    EXPECT_EQ(card_counter, 52);

}


