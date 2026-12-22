// simple rock-paper-scissors payoff game as introductory step to poker cfr solver

#include <iostream>
#include <random>
#include <array>

constexpr int ROCK = 0;
constexpr int PAPER = 1;
constexpr int SCISSORS = 2;
constexpr int SIZE = 3;
constexpr int ROUNDS = 100000;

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
int sample_action (const std:: array<double, SIZE>& probs, double r) {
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

// calculate regret of playing current hand vs other hands
// regrets = what I would have earned - what I actually earned
std::array<double, SIZE> get_regrets (int my_move, int their_move) {
    // rock, paper, scissors
    std::array<double, SIZE> regrets = {};
    int accearned = payoff(my_move, their_move);
    int indexmove = my_move;
    for (int i = 0; i < SIZE; i++) 
    {
        if (i == indexmove)
        {
            regrets[my_move] = 0;
            continue;
        }
        else
        {
            regrets[i] = PAYOFF[i][their_move] - accearned;
        }
    }
    return regrets;
}



int main() {
    std::mt19937 rng(42);
    // random value from 0 to 1
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    // instantiate probs array
    std::array<double, SIZE> probs1 = {0.5, 0.3, 0.2};
    std::array<double, SIZE> probs2 = {0.2, 0.4, 0.4};
    // keep running total
    std::array<double, SIZE> regrets = {};
    for (int i = 0; i < 2; i++)
    {
        // rng probabilities for each player
        double rp1 = dist(rng);
        double rp2 = dist(rng);
        // each player makes a different move
        int movep1 = sample_action(probs1, rp1);
        int movep2 = sample_action(probs2, rp2);
        
        regrets = get_regrets(movep1, movep2);
        for (int move = 0; move < SIZE; move++)
        {
            std::cout << regrets[move] << " ";
        }
      
    }
    


}

