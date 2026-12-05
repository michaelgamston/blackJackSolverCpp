#include <gtest/gtest.h>
#include <BlackJackSolverC++/card.h>



//test value is returned successful and the data type is correct
TEST(Card, ReturnsValue){
    Card card("Spades", "Ace", 11);

    EXPECT_EQ(card.get_value(), 11);
}

//test m_type is returned successful and the data type is correct
TEST(Card, ReturnsType){
    Card card("Spades", "Ace", 11);

    EXPECT_EQ(card.get_type(), "Ace");
}


//test suit is returned successful and the data type is correct
TEST(Card, ReturnsSuit){
    Card card("Spades", "Ace", 11);

    EXPECT_EQ(card.get_suit(), "Spades");
}

//test card with type Ace changes its value when prompted
TEST(Card, ChangesValueSuccess){
    Card card("Spades", "Ace", 11);

    card.change_value(1);
    EXPECT_EQ(card.get_value(), 1);
    card.change_value(11);
    EXPECT_EQ(card.get_value(), 11);
}

//test card with type other than Ace throws an error when value is requested to be changed 
TEST(Card, ThrowsOnWrongType){
    Card card("Spades", "Jack", 11);

    EXPECT_THROW(card.change_value(1), std::runtime_error);
}

//test change value that is not 1 or 11 throws a error
TEST(Card, ThrowsOnWrongChangeValue){
    Card card("Spades", "Ace", 11);

    EXPECT_THROW(card.change_value(5), std::runtime_error);
}