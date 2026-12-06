#include <string>
#include <stdexcept>
#include <utility>
#include<BlackJackSolverC++/card.h>

Card::Card(std::string suit, std::string type, int value) : m_suit(std::move(suit)), m_type(std::move(type)), m_value(value) {}

void Card::change_value(int new_value){

    if (new_value != 1 && new_value != 11) throw std::runtime_error("Card values can only be changed to 1 or 11");
    if (m_type != "Ace") throw std::runtime_error("Card with type \""+m_type+"\" unable to change it's value.");
    
    m_value = new_value;
}

const std::string& Card::get_suit() const{
    return m_suit;
}

const std::string& Card::get_type() const{
    return m_type;
}

int Card::get_value() const{
    return m_value;
}

