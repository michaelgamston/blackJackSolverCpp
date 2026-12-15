#pragma once
#include <vector>
#include <filesystem>
#include <BlackJackSolverC++/card.h>

struct Hyperparameters {

    double epsilon = 1.0;
    double gamma = 1.0;
    double min_alpha = 0.001; 
    double max_alpha = 1.0;
    double alpha_decay_rate = 0.08;
    int total_iterations = 100;

};

enum class Action{
    STICK = 0,
    HIT = 1
};

class Agent{
    public: 

        //virtual destructor to ensure subclass' get cleaned properly
        virtual ~Agent() = default;

    protected: 

        //file path for agent result
        std::filesystem::path m_file_pth;

        //used in training to count training iterations
        //also used in the alpha decay algorithm
        int m_iterations_left;

        //variables used to track the current hand
        int m_unused_aces; 
        std::vector<Card> m_hand;
        int m_score;
        Action m_current_action;

        //algorithmic hyperparameters and parameters
        double m_alpha; 
        Hyperparameters m_hyperparameters;

        //parameter tracking CURRENTLY NOT USED
        //possibly don't need depending on level of visualisation 
        //that I want the algorithm to output at the end
        std::vector<double> m_alpha_tracking; 
        std::vector<int> m_hand_sum_tracking;

        //training flag
        bool m_is_training;

        //might need to edit the win_case logic
        virtual void update_q_table(const int new_card_value, const Action action, const bool end_game, const bool used_an_ace) = 0;

    public: 

        Agent(Hyperparameters hyperparameters, std::filesystem::path file_pth, bool is_training);

        void create_directory();
        
        virtual std::string pick_action() = 0;

        virtual void save_policy_and_q_table() = 0;

        void hit(const Card& new_card);

        void stick();

        void reset_hand();

        void use_an_ace();

        int get_score() const;
        


};