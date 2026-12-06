#include <filesystem>
#include <fstream>
#include <BlackJackSolverC++/agentParent.h>

Agent::Agent(Hyperparameters hyperparameters, std::filesystem::path file_pth) : 
m_iterations_left(hyperparameters.total_iterations), m_unused_ace(false), m_score(0), m_hyperparameters(hyperparameters), m_file_pth(file_pth) {
    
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

void Agent::update_hyperparameter_tracking(){
    m_alpha_tracking.push_back(m_alpha);
    m_hand_sum_tracking.push_back(m_score);
}

void Agent::save_hyperparameter_tracking(){

}


#include <fstream>

std::ofstream file("output.csv");          // opens (and creates or overwrites) the file
if (!file) {                                // always check that it opened
    throw std::runtime_error("could not open output.csv");
}
file << "x,y\n";                            // header row
for (std::size_t i = 0; i < xs.size(); ++i) {
    file << xs[i] << ',' << ys[i] << '\n';
}
// no close() needed