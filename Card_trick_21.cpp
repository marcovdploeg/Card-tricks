/*
This script performs a card trick for you, where it finds your card depending on three inputs.
It will ask you to think of a card from a 21-card selection of the standard (54-card, with jokers) deck, 
and then indicate in which of the three piles it made your card is located, three times. At the end, 
it will reveal your card.

This trick works by first selecting only 21 of all possible cards, and then slicing the deck into three piles 
by placing the first card in pile 1, the second card in pile 2, the third card in pile 3, the fourth card back 
in pile 1, and so on. After the user indicates which pile contains their card, the piles are reassembled 
such that the indicated pile is in the middle. After doing this three times, the user's card will always be 
the 11th card in the deck.
*/

#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include <random>
#include <iomanip>

std::vector<std::string> card_deck() {
    // Define a 21-card subset deck, by combining suits and ranks
    std::vector<std::string> suits = {"Hearts", "Diamonds", "Clubs", "Spades"};
    std::vector<std::string> ranks = {"4", "7", "10", "Queen", "Ace"};
    std::vector<std::string> deck = {"Joker"};  // Initialize with joker, then add the rest

    for (std::string suit : suits) {
        for (std::string rank : ranks) {
            std::string card = rank + " of " + suit;
            deck.push_back(card);
        }
    }
    return deck;
}

// For legibility use 'piles' alias
using piles = std::tuple<std::vector<std::string>, std::vector<std::string>, std::vector<std::string>>;
piles deal_into_piles(std::vector<std::string> deck) {
    // Slice the card deck into three piles as described above
    std::vector<std::string> pile1 = {};
    std::vector<std::string> pile2 = {};
    std::vector<std::string> pile3 = {};

    int i = 0;
    while (i < deck.size()) {
        pile1.push_back(deck[i]);
        pile2.push_back(deck[i+1]);
        pile3.push_back(deck[i+2]);
        i += 3;
    }

    return {pile1, pile2, pile3};
}

std::vector<std::string> combine_piles(
    std::vector<std::string> pile1,
    std::vector<std::string> pile2,
    std::vector<std::string> pile3,
    int chosen_pile_index
) {
    // Combine the three piles back into a single deck, with the chosen pile in the middle
    std::vector<std::string> new_deck = {};
    if (chosen_pile_index == 1) {
        new_deck.insert(new_deck.end(), pile2.begin(), pile2.end());
        new_deck.insert(new_deck.end(), pile1.begin(), pile1.end());
        new_deck.insert(new_deck.end(), pile3.begin(), pile3.end());
    } else if (chosen_pile_index == 2) {
        new_deck.insert(new_deck.end(), pile1.begin(), pile1.end());
        new_deck.insert(new_deck.end(), pile2.begin(), pile2.end());
        new_deck.insert(new_deck.end(), pile3.begin(), pile3.end());
    } else {  // chosen_pile_index == 3
        new_deck.insert(new_deck.end(), pile1.begin(), pile1.end());
        new_deck.insert(new_deck.end(), pile3.begin(), pile3.end());
        new_deck.insert(new_deck.end(), pile2.begin(), pile2.end());
    }
    return new_deck;
}

int check_input() {
    // Check if the input is actually 1, 2 or 3, in 4 steps:
    // 1 read input as string, 
    // 2 check if convert to int possible, 
    // 3 check if convert to int is different form convert to double, 
    // 4 check 1-3 range
    int chosen_pile_index;
    std::string input;

    while (true) {
        std::cout << "\nEnter 1, 2, or 3: ";
        // Step 1: read the entire line as a string
        std::getline(std::cin, input);

        // Step 2: try to convert to int
        // pos gives the position where conversion stopped, to check for extra characters, in an input like "2ab"
        size_t pos;
        try {
            chosen_pile_index = std::stoi(input, &pos);  // converted int

            // Step 3: check if the entire string was converted to int (no extra characters)
            // and if converting to double gives the same value (no fractional part)
            double double_value = std::stod(input, &pos);  // converted double
            if (pos != input.length() || static_cast<int>(double_value) != double_value) {
                std::cout << "Error: input must be a whole number and/or numeric only.\n";
                continue;  // skip the rest of the code and start the loop again
            }

            // Step 4: check if the value is within the valid range
            if (chosen_pile_index >= 1 && chosen_pile_index <= 3) {
                break;  // valid input, exit the loop
            } else {
                std::cout << "Error: input must be 1, 2, or 3.\n";
            }
        } catch (const std::invalid_argument&) {
            // Conversion to int/double failed in stoi/stod (non-numeric input)
            std::cout << "Error: input must be numeric only.\n";
        } catch (const std::out_of_range&) {
            // Number is too large for int so stoi failed
            std::cout << "Error: input must not be that large.\n";
        }
    }
    return chosen_pile_index;
}

int main() {
    std::vector<std::string> deck = card_deck();
    std::cout << "Think of a card from the following 21-card deck:\n";
    // Print 3 cards per row
    int i = 0;
    while (i < deck.size()) {
        std::cout << deck[i] << ", " << deck[i + 1] << ", " << deck[i + 2] << std::endl;
        i += 3;
    }

    std::cout << "\nPress Enter when you are ready...";
    std::cin.ignore();  // Wait for user to press Enter

    // Shuffle the deck (randomize)
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(deck.begin(), deck.end(), gen);

    // Card pile rounds
    std::cout << "\nWe will now deal the cards into three piles, three times.\n";
    for (int round = 0; round < 3; round++) {
        piles current_piles = deal_into_piles(deck);
        std::vector<std::string> pile1 = std::get<0>(current_piles);
        std::vector<std::string> pile2 = std::get<1>(current_piles);
        std::vector<std::string> pile3 = std::get<2>(current_piles);

        std::cout << "\nRound " << (round + 1) << ": Which pile contains your card?\n";
        // Print headers with fixed width
        std::cout << std::left;  // left-align text
        std::cout << std::setw(20) << "Pile 1"
                  << std::setw(20) << "Pile 2"
                  << std::setw(20) << "Pile 3" << std::endl;
        std::cout << std::setw(20) << "------"
                  << std::setw(20) << "------"
                  << std::setw(20) << "------" << std::endl;

        // Iterate and print with fixed width
        for (size_t i = 0; i < pile1.size(); ++i) {
            std::cout << std::setw(20) << pile1[i]
                      << std::setw(20) << pile2[i]
                      << std::setw(20) << pile3[i] << std::endl;
        }

        int chosen_pile_index = check_input();
        // Reset the deck for next round or to find the card
        deck = combine_piles(pile1, pile2, pile3, chosen_pile_index);
    }

    std::cout << "\nWe shall now use magic to determine your card..." << std::endl;
    std::cout << "Your card is: " << deck[10] << "!" << std::endl;  // 11th card is at index 10
    return 0;
}