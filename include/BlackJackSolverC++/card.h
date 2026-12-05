#pragma once
#include <string>


class Card{

    private: 
        const std::string m_suit; 
        const std::string m_type; 
        int m_value; 

    public:
        
        Card(std::string suit, std::string type, int value);

        void change_value(int new_value);

        const std::string& get_suit() const;

        const std::string& get_type() const;

        int get_value() const;
};