// implementation of kuhn poker (3 cards total: Jack, King, Queen), one chip per player pre flop, one betting round, wiin via high card
#include <array>
#include <string>
#include <iostream>
#include <map>

constexpr int JACK = 0;
constexpr int QUEEN = 1;
constexpr int KING = 2;

constexpr int PLAYER1 = 0;
constexpr int PLAYER2 = 1;
constexpr int NUM_ACTIONS = 2;
constexpr int ITERATIONS = 100000;

struct Node {
    std::array<double, NUM_ACTIONS> regret_sum = {};
    std::array<double, NUM_ACTIONS> strategy_sum = {};
};

std::map<std::string, Node> nodes;

// return current card and history
std::string make_key (int card, const std::string& history)
{
    return std::to_string(card) + history;
}

// Jack = 0, Queen = 1, King = 2
int kuhn_payoff (int card1, int card2, const std::string& history) {
    int payoff = 0;
    // both players check
    if (history == "pp")
    {
        if (card1 > card2)
        {
            payoff = 1;
        }
        else
        {
            payoff = -1;
        }
    }
    // player 1 bets player 2 folds
    else if (history == "bp")
    {
        payoff = 1;
    }
    // if player 1 bets player 2 calls
    else if (history == "bb")
    {
        if (card1 > card2)
        {
            payoff = 2;
        }
        else
        {
            payoff = -2;
        }
    }
    // player 1 checks, player 2 bets, player 1 folds
    else if (history == "pbp")
    {
        payoff = -1;
    }
    // player 1 checks, player 2 bets, player 1 calls
    else if (history == "pbb")
    {
        if (card1 > card2)
        {
            payoff = 2;
        }
        else
        {
            payoff = -2;
        }
    }
    return payoff;
}

// return probabilities for next move
std::array<double, NUM_ACTIONS> get_strategy (const std::array<double, NUM_ACTIONS>& regret_sum)
{
    std::array<double, NUM_ACTIONS> newregretsum = {};
    // regret_sum holds total regrets for checking and betting
    double total = 0.0;
    for (int i = 0; i < NUM_ACTIONS; i++)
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
    
    for (int j = 0; j < NUM_ACTIONS; j++)
    {
        if (total > 0)
        {
            newregretsum[j] = newregretsum[j]/total;
        }
        else
        {
            newregretsum[j] = 1.0/2.0;
        }
    }
    return newregretsum;
}

// checks to see whose turn it is
int current_player (const std::string& history) {
    // if string length is even, it is player 1's turn
    if (history.size() % 2 == 0)
    {
        return PLAYER1;
    }
    return PLAYER2;
}

// check to see if hand is over
bool is_terminal (const std::string& history) {
    if (history == "pp" || history == "bp" || history == "bb" || history == "pbp" || history == "pbb")
    {
        return true;
    }
    return false;
}

// expected chips from this point on in this hand
double hand_value (const std::array<int, 2>& cards, const std::string& history) {
    // if the hand is over then simply score it using the payoffs
    if (is_terminal(history))
    {
        return kuhn_payoff(cards[0], cards[1], history);
    }
    
    // get strategy of whoever's turn it is
    int player = current_player(history);
    std::string key = make_key(cards[player], history);
    std::array<double, NUM_ACTIONS> strategy = get_strategy(nodes[key].regret_sum);

    // value
    double pass_value = hand_value(cards, history + "p");
    double bet_value = hand_value(cards, history + "b");

    return strategy[0] * pass_value + strategy[1] * bet_value;
}

// cfr calculations for both players
double cfr (const std::array<int, 2>& cards, const std::string& history, double reach1, double reach2) {
    double pass_value = 0.0;
    double bet_value = 0.0;

    // if the hand is over then simply score it using the payoffs
    if (is_terminal(history))
    {
        return kuhn_payoff(cards[0], cards[1], history);
    }

    // get strategy of whoever's turn it is
    int player = current_player(history);
    std::string key = make_key(cards[player], history);
    std::array<double, NUM_ACTIONS> strategy = get_strategy(nodes[key].regret_sum);

    // value
    if (player == PLAYER1)
    {
        pass_value = cfr(cards, history + "p", reach1 * strategy[0], reach2);
        bet_value = cfr(cards, history + "b", reach1 * strategy[1], reach2);
    }
    else
    {
        pass_value = cfr(cards, history + "p", reach1, reach2 * strategy[0]);
        bet_value = cfr(cards, history + "b", reach1, reach2 * strategy[1]);
    }   

    //average value of this point in the hand
    double value = strategy[0] * pass_value + strategy[1] * bet_value;

    //update regrets and strategies
    Node& node = nodes[key];
    if (player == PLAYER1)
    {
        node.regret_sum[0] += reach2 * (pass_value - value);
        node.regret_sum[1] += reach2 * (bet_value - value);
        node.strategy_sum[0] += reach1 * strategy[0];
        node.strategy_sum[1] += reach1 * strategy[1];
    }
    else
    {
        node.regret_sum[0] += reach1 * (value - pass_value);
        node.regret_sum[1] += reach1 * (value - bet_value);
        node.strategy_sum[0] += reach2 * strategy[0];
        node.strategy_sum[1] += reach2 * strategy[1];
    }
   
    return value;
}

int main () {
    // train on all six deals, many times
    for (int i = 0; i < ITERATIONS; i++)
    {
        for (int card1 = JACK; card1 <= KING; card1++)
        {
            for (int card2 = JACK; card2 <= KING; card2++)
            {
                // both players can't hold the same card
                if (card1 != card2)
                {
                    cfr({card1, card2}, "", 1.0, 1.0);
                }
            }
        }
    }

    // print the average strategy for each situation
    for (const auto& [key, node] : nodes)
    {
        std::array<double, NUM_ACTIONS> average = get_strategy(node.strategy_sum);
        std::cout << key << ": pass " << average[0] << ", bet " << average[1] << "\n";
    }
}

