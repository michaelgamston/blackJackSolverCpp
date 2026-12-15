#pragma once
#include <array>
#include <BlackJackSolverC++/agentParent.h>


class Finite_agent : public Agent{

    std::array<std::array<double, 10>, 19> q_table;

};