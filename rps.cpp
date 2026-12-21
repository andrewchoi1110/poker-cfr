// simple rock-paper-scissors payoff game as introductory step to poker cfr solver

#include <iostream>
#include <random>
#include <array>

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

// randomly generated move
int sample_action (const std:: array<double, SIZE>& probs, double r) {\
    // probs contains the probability range of playing rock, paper, or scissors
    double rock_highestprob = probs[ROCK];
    double paper_highestprob = probs[ROCK] + probs[PAPER];
    if (r < rock_highestprob)
    {
        return ROCK;
    }
    else if (r < paper_highestprob)
    {
        return PAPER;
    }
    else
    {
        return SCISSORS;
    }
}



int main() {
    std::mt19937 rng(42);
    // random value from 0 to 1
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    double r = dist(rng);
    // instantiate probs array
    std::array<double, SIZE> probs = {0.5, 0.3, 0.2};
    std::cout << payoff(ROCK, sample_action(probs, r));
    return 0;
}

