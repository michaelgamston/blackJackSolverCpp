![CI](https://github.com/michaelgamston/blackJackSolverCpp/actions/workflows/ci.yaml/badge.svg)

# BlackJack Solver (C++)

A Q-learning agent that learns a near-optimal hit/stick strategy for a simplified game of blackjack. It is written in modern C++.

## Disclaimer
This readme has been configured by AI (claude) for readability and flow. The project design and code are wholly my own.

## The problem

The agent plays a simplified version of blackjack: it draws cards and decides whether to **hit** or **stick**, trying to finish as close to 21 as possible without going bust. Aces count as 11 or 1. Rewards grow with the square of the final score, so a higher total is worth disproportionately more.

The agent learns with **Q-learning**:

- It keeps a table of expected rewards for each (state, action) pair.
- It explores with an epsilon-greedy policy.
- It updates the table with the Bellman equation, using a learning rate that decays over training.
- When training finishes, the best action for each state is saved as a policy.

There are two variants:

| Variant | Deck | State the agent sees |
|---|---|---|
| **Infinite** | Cards are replaced after drawing | Hand total, whether it holds a usable ace |
| **Finite** | Cards are removed from the shoe | Hand total, usable ace, and the probability of busting on the next card, worked out by counting cards |

## Status

Work in progress.

- [x] `Card` class with unit tests
- [x] CMake build and GoogleTest setup
- [x] CI on GitHub Actions
- [x] `Deck`
- [ ] `Agent` base class
- [ ] Infinite and finite agents
- [ ] `Dealer` / game loop
- [ ] Training, then saving and loading policies

## Building and testing

Requirements: CMake 3.22+ and a C++17 compiler. GoogleTest is downloaded automatically.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Project layout

```
include/BlackJackSolverC++/   public headers
src/                          library source
test/                         GoogleTest unit tests
```
