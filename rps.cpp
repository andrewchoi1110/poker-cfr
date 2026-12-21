// simple rock-paper-scissors payoff game as introductory step to poker cfr solver

#include <iostream>

constexpr int ROCK = 0;
constexpr int PAPER = 1;
constexpr int SCISSORS = 2;
constexpr int SIZE = 3;

// table for tie, loss, and win scenario (3x3)
// rock, paper, scissros, in that order
constexpr int PAYOFF[SIZE][SIZE] = {
    // if i play rock
    {0, -1, 1},
    // if i play paper
    {1, 0, -1},
    // if i play scissors
    {-1, 1, 0}
};


int payoff (int myturn, int theirturn) {
    return PAYOFF[myturn][theirturn];
}

int main() {
    std::cout << payoff(ROCK, PAPER);
    return 0;
}

