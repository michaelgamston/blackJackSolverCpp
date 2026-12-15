#include <filesystem>
#include <fstream>
#include <string>
#include <array>
#include <BlackJackSolverC++/agentParent.h>

Agent::Agent(Hyperparameters hyperparameters, std::filesystem::path file_pth, bool is_training) : 
m_file_pth(file_pth), m_iterations_left(hyperparameters.total_iterations), m_unused_aces(0), m_score(0), m_hyperparameters(hyperparameters), m_is_training(is_training)  {
    
    // check hyperparameters are within the correct ranges
    if (m_iterations_left < 1) throw std::runtime_error("Must have at least 1 training iteration");
    if (m_hyperparameters.epsilon <= 0 || m_hyperparameters.epsilon > 1) throw std::runtime_error("epsilon must be greater than 0 with a upper bound of 1.");
    if (m_hyperparameters.min_alpha <= 0 || m_hyperparameters.min_alpha > 1) throw std::runtime_error("min_alpha must be greater than 0 with a upper bound of 1.");
    if (m_hyperparameters.max_alpha <= 0 || m_hyperparameters.max_alpha > 1) throw std::runtime_error("max_alpha must be greater than 0 with a upper bound of 1.");
    if (m_hyperparameters.alpha_decay_rate <= 0 || m_hyperparameters.alpha_decay_rate > 1) throw std::runtime_error("alpha_decay_rate must be greater than 0 with a upper bound of 1.");
    if (m_hyperparameters.gamma <= 0 || m_hyperparameters.gamma > 1) throw std::runtime_error("gamma must be greater than 0 with a upper bound of 1.");
    
};

void Agent::create_directory(){
    //check directory for result storage is unique
    bool dir = std::filesystem::create_directories(m_file_pth);
    if (!dir) throw std::runtime_error("Given directory path exsists. Unique directory required.");
}

void Agent::hit(const Card& new_card){
    //decides how to update the q table after each turn in training
    //updates score tracking otherwise

    if (new_card.get_type() == "Ace") m_unused_aces++;
    m_score += new_card.get_value();
    m_current_action = Action::HIT;
    bool used_an_ace = false;

    if (m_score > 21 && m_unused_aces > 0){
        used_an_ace = true;
        use_an_ace();
    }
    
    if (m_is_training){
        //boolean operation to see the game is over or not
        bool end_game = m_score >= 21;
    
        // update the q table with the result
        update_q_table(new_card.get_value(), m_current_action, end_game, used_an_ace);
        
    }
    
}

void Agent::stick(){
    //updates training table in the event the agent sticks
    m_current_action = Action::STICK;
    if (m_is_training){
        bool end_game = true; 
        int card_value = 0; //place holder as sticking means the agent receives no card
        bool used_an_ace = false;
        update_q_table(card_value, m_current_action, end_game, used_an_ace);
    }
}

void Agent::reset_hand(){
    m_unused_aces = 0;
    m_hand.clear();
    m_score = 0;
}

void Agent::use_an_ace(){
    //when an ace is used this function decrements usable ace counter
    //sets the used ace flag to true and decrements the score by 10 
    if (m_unused_aces > 0){
        m_unused_aces--;
        m_score -= 10;
    }
    else{
        throw std::logic_error("use_an_ace unable to complete. There is no ace to use.");
    }
}

int Agent::get_score() const{
    return m_score;
}