#include <gtest/gtest.h>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <BlackJackSolverC++/agentParent.h>
#include <BlackJackSolverC++/card.h>

// Agent is abstract (it has pure virtual functions), so it can't be created
// directly. This minimal subclass fills them in with do-nothing versions so the
// shared base-class behaviour can be tested.
class TestAgent : public Agent {
    public:
        using Agent::Agent;   // reuse Agent's constructor
        void update_q_table(int, Action, bool, bool) override {}
        std::string pick_action() override { return "stick"; }
        void save_policy_and_q_table() override {}
};

// ---------- Constructor ----------

//test the default hyperparameters are valid
TEST(Agent, ConstructsWithDefaultHyperparameters){
    EXPECT_NO_THROW(TestAgent agent(Hyperparameters{}, "unused", false));
}

//test an epsilon of 0 is rejected
TEST(Agent, ThrowsOnInvalidEpsilon){
    Hyperparameters hp;
    hp.epsilon = 0.0;

    EXPECT_THROW(TestAgent agent(hp, "unused", false), std::runtime_error);
}

//test a gamma above 1 is rejected
TEST(Agent, ThrowsOnInvalidGamma){
    Hyperparameters hp;
    hp.gamma = 1.5;

    EXPECT_THROW(TestAgent agent(hp, "unused", false), std::runtime_error);
}

// ---------- create_directory ----------

//test the run directory is created, and creating it a second time throws
TEST(Agent, CreateDirectoryRequiresUniquePath){
    const std::filesystem::path run_dir = std::filesystem::temp_directory_path() / "bjs_test_create_directory";
    std::filesystem::remove_all(run_dir);   // clear anything left by a previous run

    TestAgent agent(Hyperparameters{}, run_dir, false);

    EXPECT_NO_THROW(agent.create_directory());
    EXPECT_TRUE(std::filesystem::exists(run_dir));
    EXPECT_THROW(agent.create_directory(), std::runtime_error);

    std::filesystem::remove_all(run_dir);
}

// ---------- hit ----------

//test normal cards add their value to the score
TEST(Agent, HitAddsCardValues){
    TestAgent agent(Hyperparameters{}, "unused", false);

    agent.hit(Card("Spades", "7", 7));
    agent.hit(Card("Hearts", "5", 5));

    EXPECT_EQ(agent.get_score(), 12);
}

//test a single ace counts as 11
TEST(Agent, SingleAceCountsAsEleven){
    TestAgent agent(Hyperparameters{}, "unused", false);

    agent.hit(Card("Spades", "Ace", 11));

    EXPECT_EQ(agent.get_score(), 11);
}

//test an ace drops to 1 when the hand would otherwise go bust (Ace + 9 + 5 = 15, not 25)
TEST(Agent, AceSavesHandFromBust){
    TestAgent agent(Hyperparameters{}, "unused", false);

    agent.hit(Card("Spades", "Ace", 11));
    agent.hit(Card("Hearts", "9", 9));
    agent.hit(Card("Clubs", "5", 5));

    EXPECT_EQ(agent.get_score(), 15);
}

//test two aces make 12, not 22
TEST(Agent, TwoAcesMakeTwelve){
    TestAgent agent(Hyperparameters{}, "unused", false);

    agent.hit(Card("Spades", "Ace", 11));
    agent.hit(Card("Hearts", "Ace", 11));

    EXPECT_EQ(agent.get_score(), 12);
}

// ---------- reset_hand ----------

//test reset_hand brings the score back to 0
TEST(Agent, ResetHandClearsScore){
    TestAgent agent(Hyperparameters{}, "unused", false);

    agent.hit(Card("Spades", "7", 7));
    agent.hit(Card("Hearts", "5", 5));
    agent.reset_hand();

    EXPECT_EQ(agent.get_score(), 0);
}

// ---------- use_an_ace ----------

//test using an ace when there are none throws
TEST(Agent, UseAnAceWithoutAceThrows){
    TestAgent agent(Hyperparameters{}, "unused", false);

    EXPECT_THROW(agent.use_an_ace(), std::logic_error);
}
