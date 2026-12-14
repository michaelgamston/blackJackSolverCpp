#include <filesystem>
#include <fstream>
#include <string>
#include <array>
#include <BlackJackSolverC++/agentParent.h>

Agent::Agent(Hyperparameters hyperparameters, std::filesystem::path file_pth, bool is_training) : 
m_iterations_left(hyperparameters.total_iterations), m_unused_aces(0), m_score(0), m_hyperparameters(hyperparameters), m_file_pth(file_pth), m_is_training(is_training), m_used_an_ace(false) {
    
    // check hyperparameters are within the correct ranges
    if (m_iterations_left < 1) throw std::runtime_error("Must have at least 1 training iteration");
    if (m_hyperparameters.epsilon <= 0 || m_hyperparameters.epsilon > 1) throw std::runtime_error("epsilon must be greater than 0 with a upper bound of 1.");
    if (m_hyperparameters.min_alpha <= 0 || m_hyperparameters.min_alpha > 1) throw std::runtime_error("min_alpha must be greater than 0 with a upper bound of 1.");
    if (m_hyperparameters.max_alpha <= 0 || m_hyperparameters.max_alpha > 1) throw std::runtime_error("max_alpha must be greater than 0 with a upper bound of 1.");
    if (m_hyperparameters.alpha_decay_rate <= 0 || m_hyperparameters.alpha_decay_rate > 1) throw std::runtime_error("alpha_decay_rate must be greater than 0 with a upper bound of 1.");
    if (m_hyperparameters.gamma <= 0 || m_hyperparameters.gamma > 1) throw std::runtime_error("gamma must be greater than 0 with a upper bound of 1.");
    
    //check directory for result storage is unique
    bool dir = std::filesystem::create_directories(m_file_pth);
    if (!dir) throw std::runtime_error("Given directory path exsists. Unique directory required.");

};

void Agent::update_q_table(const int new_card_value, const Action action, const bool end_game, const bool used_an_ace){
    // updates the q table
    // q table will be different size depending on finite or infinte hands
    throw std::logic_error("Agent parent class update_q_tabled called. Child class must overwrite this function.");
}

void Agent::pick_action(){
    // pick an action based of either the policy (trained) or q table (training)
    throw std::logic_error("Agent parent class pick_action called. Child class must overwrite this function.");
}

void Agent::save_policy_and_q_table(){
    // outputs the learned policy and q table
    throw std::logic_error("Agent parent class save_policy_and_q_table called. Child class must overwrite this function.");
}

void Agent::hit(const Card& new_card){
    //decides how to update the q table after each turn in training
    //updates score tracking otherwise

    if (new_card.get_type() == "Ace") m_unused_aces++;
    m_score += new_card.get_value();
    m_current_action = Action::HIT;

    
    if (m_is_training){
        bool end_game;
        //game ends winning on exactly 21 or agent goes bust
        if (m_score >= 21){
            end_game = true;
        }
        //game continues case where score is less than 21
        if (m_score < 21){
            end_game = false;
        }
        //game continues, agent looses but has an unsed ace
        if (m_score < 21 && m_unused_aces > 0){
            end_game = false;
            use_an_ace();
        }
        // update the q table with the result
        update_q_table(new_card.get_value(), m_current_action, end_game, m_used_an_ace);
        
    }
    else{
        //in non-training loops aces can still be used when the agent
        //would otherwise go bust
        if (m_score < 21 && m_unused_aces > 0){
            use_an_ace();
        }
    }
}

void Agent::stick(){
    //updates training table in the event the agent sticks
    if (m_is_training){
        bool end_game = true; 
        int card_value = 0; //place holder as sticking means the agent receives no card
        update_q_table(card_value, m_current_action, end_game, m_used_an_ace);
    }
}

void Agent::reset_hand(){
    m_unused_aces = 0;
    m_used_an_ace = false; 
    m_hand.clear();
    m_score = 0;
}

void Agent::use_an_ace(){
    //when an ace is used this function decrements usable ace counter
    //sets the used ace flag to true and decrements the score by 10 
    if (m_unused_aces > 0){
        m_unused_aces--;
        m_used_an_ace = true;
        m_score -= 10;
    }
    else{
        throw std::logic_error("use_an_ace unable to complete. There is no ace to use.");
    }
}

int Agent::get_score() const{
    return m_score;
}