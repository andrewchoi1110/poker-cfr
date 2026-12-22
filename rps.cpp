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
// return probabilities for next move
std::array<double, SIZE> get_strategy (const std::array<double, SIZE>& regret_sum)
{
    std::array<double, SIZE> newregretsum = {};
    // regret_sum holds total regrets for rock, paper, and scissors
    double total = 0.0;
    for (int i = 0; i < SIZE; i++)
    {
        // for any negative regrets, change regret to 0 because what you played is better than what you could have played
        if (regret_sum[i] < 0)
        {
            newregretsum[i] = 0;
        }
        else
        {
            newregretsum[i] = regret_sum[i];
        }
        total += newregretsum[i];
    }
    
    for (int j = 0; j < SIZE; j++)
    {
        if (total > 0)
        {
            newregretsum[j] = newregretsum[j]/total;
        }
        else
        {
            newregretsum[j] = 1.0/3.0;
        }
    }
    return newregretsum;
}


int main() {
    std::mt19937 rng(42);
    // random value from 0 to 1
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    // instantiate array of regret for opponent1
    std::array<double, SIZE> regret_sum1 = {};
    // instantiate array of opponent2 for regret
    std::array<double, SIZE> regret_sum= {};
    // keep running total
    std::array<double, SIZE> regrets = {};
    std::array<double, SIZE> regrets1 = {};
    // running total for each hand to calculate average
    std::array<double, SIZE> runningtotalhands = {};

    for (int i = 0; i < ROUNDS; i++)
    {
        // probabilities for next move 
        std::array<double, SIZE> probs2 = get_strategy(regret_sum);
        std::array<double, SIZE> probs1 = get_strategy(regret_sum1);

        // rng probabilities for each player
        double rp1 = dist(rng);
        double rp2 = dist(rng);
        
        
        // each player makes a different move
        int movep1 = sample_action(probs1, rp1);
        int movep2 = sample_action(probs2, rp2);
        
        // calculate regrets
        regrets = get_regrets(movep2, movep1);
        regrets1 = get_regrets(movep1, movep2);
       
        // recalculate probabilities based on regrets of opponent's move
        for (int move = 0; move < SIZE; move++)
        {
            regret_sum[move] += regrets[move];
            regret_sum1[move] += regrets1[move];
            runningtotalhands[move] += probs1[move];
        }

    }

    std::array<double, SIZE> learned = get_strategy(regret_sum);
    std::array<double, SIZE> learned1 = get_strategy(regret_sum1);
    std::cout << learned[ROCK] << " " << learned[PAPER] << " " << learned[SCISSORS] << "\n";
    std::cout << learned1[ROCK] << " " << learned1[PAPER] << " " << learned1[SCISSORS] << "\n";
    std::cout << runningtotalhands[ROCK]/ROUNDS << " " << runningtotalhands[PAPER]/ROUNDS << " " << runningtotalhands[SCISSORS]/ROUNDS << "\n";
    

}

