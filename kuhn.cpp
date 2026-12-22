#include <string>
#include <iostream>
constexpr int JACK = 0;
constexpr int QUEEN = 1;
constexpr int KING = 2;

// implementation of kuhn poker (3 cards total: Jack, King, Queen), one chip per player pre flop, one betting round, wiin via high card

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

int main () {
    std::cout << kuhn_payoff(JACK, KING, "bp");
}

