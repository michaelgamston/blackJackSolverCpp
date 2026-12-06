#pragma once
#include <vector>
#include <filesystem>
#include <BlackJackSolverC++/card.h>

struct Hyperparameters {

    double epsilon;
    double gamma;
    double min_alpha; 
    double max_alpha;
    double alpha_decay_rate;
    int total_iterations;

};

class Agent{
    private: 

        //file path for agent result
        std::filesystem::path m_file_pth;

        //used in training to count training iterations
        //also used in the alpha decay algorithm
        int m_iterations_left;

        //variables used to track the current hand
        bool m_unused_ace; 
        std::vector<Card> m_hand;
        int m_score;

        //algorithmic hyperparameters and parameters
        double m_alpha; 
        Hyperparameters m_hyperparameters;

        //parameter tracking
        //possibly don't need depending on level of visualisation 
        //that I want the algorithm to output at the end
        std::vector<double> m_alpha_tracking; 
        std::vector<int> m_hand_sum_tracking;


    public: 

        Agent(Hyperparameters hyperparameters, std::filesystem::path file_pth);

        void update_hyperparameter_tracking();

        void save_hyperparameter_tracking();

        void update_q_table();

        void pick_action(bool training = false);

        void save_policy_and_q_table();


};