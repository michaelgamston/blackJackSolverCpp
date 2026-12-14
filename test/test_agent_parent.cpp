#include <gtest/gtest.h>
#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>
#include <BlackJackSolverC++/agentParent.h>
#include <BlackJackSolverC++/card.h>

// Fixture: every test gets its own unique temporary folder, because the
// Agent constructor creates its run directory and refuses one that exists.
// SetUp runs before each test and TearDown after it, even when the test fails.
class AgentTest : public ::testing::Test {
    protected:

        std::filesystem::path m_base_dir;   // unique folder owned by this test
        std::filesystem::path m_run_dir;    // the path handed to the Agent (not created yet)

        void SetUp() override {
            const std::string test_name = ::testing::UnitTest::GetInstance()->current_test_info()->name();
            const std::string unique = std::to_string(std::random_device{}());

            m_base_dir = std::filesystem::temp_directory_path() / ("bjs_agent_test_" + test_name + "_" + unique);
            std::filesystem::create_directories(m_base_dir);
            m_run_dir = m_base_dir / "run";
        }

        void TearDown() override {
            std::filesystem::remove_all(m_base_dir);
        }

        // a set of hyperparameters that are all within the valid ranges
        static Hyperparameters valid_hyperparameters(){
            Hyperparameters hp;
            hp.epsilon = 1.0;
            hp.gamma = 1.0;
            hp.min_alpha = 0.001;
            hp.max_alpha = 1.0;
            hp.alpha_decay_rate = 0.08;
            hp.total_iterations = 100;
            return hp;
        }
};

// ---------- Constructor ----------

//test valid hyperparameters construct and the run directory is created
TEST_F(AgentTest, ConstructsWithValidHyperparameters){
    EXPECT_NO_THROW({ Agent agent(valid_hyperparameters(), m_run_dir, false); });
    EXPECT_TRUE(std::filesystem::exists(m_run_dir));
}

//test an epsilon of 0 is rejected
TEST_F(AgentTest, ThrowsOnInvalidEpsilon){
    Hyperparameters hp = valid_hyperparameters();
    hp.epsilon = 0.0;

    EXPECT_THROW({ Agent agent(hp, m_run_dir, false); }, std::runtime_error);
}

//test a gamma above 1 is rejected
TEST_F(AgentTest, ThrowsOnInvalidGamma){
    Hyperparameters hp = valid_hyperparameters();
    hp.gamma = 1.5;

    EXPECT_THROW({ Agent agent(hp, m_run_dir, false); }, std::runtime_error);
}

//test a run directory that already exists is rejected
TEST_F(AgentTest, ThrowsOnExistingDirectory){
    std::filesystem::create_directories(m_run_dir);

    EXPECT_THROW({ Agent agent(valid_hyperparameters(), m_run_dir, false); }, std::runtime_error);
}

// ---------- hit ----------

//test normal cards add their value to the score
TEST_F(AgentTest, HitAddsCardValues){
    Agent agent(valid_hyperparameters(), m_run_dir, false);

    agent.hit(Card("Spades", "7", 7));
    agent.hit(Card("Hearts", "5", 5));

    EXPECT_EQ(agent.get_score(), 12);
}

//test a single ace counts as 11
TEST_F(AgentTest, SingleAceCountsAsEleven){
    Agent agent(valid_hyperparameters(), m_run_dir, false);

    agent.hit(Card("Spades", "Ace", 11));

    EXPECT_EQ(agent.get_score(), 11);
}

//test an ace drops to 1 when the hand would otherwise go bust (Ace + 9 + 5 = 15, not 25)
TEST_F(AgentTest, AceSavesHandFromBust){
    Agent agent(valid_hyperparameters(), m_run_dir, false);

    agent.hit(Card("Spades", "Ace", 11));
    agent.hit(Card("Hearts", "9", 9));
    agent.hit(Card("Clubs", "5", 5));

    EXPECT_EQ(agent.get_score(), 15);
}

//test two aces make 12, not 22
TEST_F(AgentTest, TwoAcesMakeTwelve){
    Agent agent(valid_hyperparameters(), m_run_dir, false);

    agent.hit(Card("Spades", "Ace", 11));
    agent.hit(Card("Hearts", "Ace", 11));

    EXPECT_EQ(agent.get_score(), 12);
}

// ---------- reset_hand ----------

//test reset_hand brings the score back to 0
TEST_F(AgentTest, ResetHandClearsScore){
    Agent agent(valid_hyperparameters(), m_run_dir, false);

    agent.hit(Card("Spades", "7", 7));
    agent.hit(Card("Hearts", "5", 5));
    agent.reset_hand();

    EXPECT_EQ(agent.get_score(), 0);
}

// ---------- use_an_ace ----------

//test using an ace when there are none throws
TEST_F(AgentTest, UseAnAceWithoutAceThrows){
    Agent agent(valid_hyperparameters(), m_run_dir, false);

    EXPECT_THROW(agent.use_an_ace(), std::logic_error);
}
