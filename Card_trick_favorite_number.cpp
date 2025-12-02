/*
This script performs a card trick for you, where it finds your card depending on three inputs.
It will ask you to think of a card from a 16-card selection of the standard (54-card, with jokers) deck, 
then for your favorite number between 1 and 16, and then indicate in which of the four piles it made 
your card is located, twice. At the end, it will reveal your card at the position of your favorite number.

This trick works by first selecting only 16 of all possible cards, and then slicing the deck into four piles 
by placing the first card in pile 1, the second card in pile 2, the third card in pile 3, the fourth card in 
pile 4, the fifth card back in pile 5, and so on. After the user indicates which pile contains their card, 
the piles are reassembled depending on the favorite number. Namely, we take the favorite number (e.g. 14),
subtract 1 (e.g. 14-1=13), then divide this by 4 (e.g. 13/4=3 rest 1). Then the first time, we place the chosen
pile at a position depending on the rest (e.g. position 1 means 1 other pile on top, the rest below). After this
we make piles a second time, and now place the chosen pile depending on the quotient (e.g. position 3 so all 
three piles on top). Now the user's card will always be the card at the position of the favorite number 
(e.g. 14th) in the deck.
*/

#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include <random>
#include <iomanip>
#include <chrono>
#include <thread>

std::vector<std::string> card_deck() {
    // Take a random 16-card subset deck, by combining suits and ranks
    std::vector<std::string> suits = {"Hearts", "Diamonds", "Clubs", "Spades"};
    std::vector<std::string> ranks = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};
    std::vector<std::string> deck = {"Red Joker", "Black Joker"};

    for (std::string suit : suits) {
        for (std::string rank : ranks) {
            std::string card = rank + " of " + suit;
            deck.push_back(card);
        }
    }

    // Take 16 random cards
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(deck.begin(), deck.end(), gen);
    deck.resize(16);
    
    return deck;
}

// For legibility use 'piles' alias
using piles = std::tuple<std::vector<std::string>, std::vector<std::string>, 
                        std::vector<std::string>, std::vector<std::string>>;
piles deal_into_piles(std::vector<std::string> deck) {
    // Slice the card deck into four piles as described above
    std::vector<std::string> pile1 = {};
    std::vector<std::string> pile2 = {};
    std::vector<std::string> pile3 = {};
    std::vector<std::string> pile4 = {};

    int i = 0;
    while (i < deck.size()) {
        pile1.push_back(deck[i]);
        pile2.push_back(deck[i+1]);
        pile3.push_back(deck[i+2]);
        pile4.push_back(deck[i+3]);
        i += 4;
    }

    return {pile1, pile2, pile3, pile4};
}

std::vector<int> determine_indices(int favorite_number) {
    // Determine the pile indices based on the favorite number
    int quotient = (favorite_number - 1) / 4;
    int remainder = (favorite_number - 1) % 4;
    return {remainder, quotient};  // in the order we use them
}

std::vector<std::string> combine_piles(
    std::vector<std::string> pile1,
    std::vector<std::string> pile2,
    std::vector<std::string> pile3,
    std::vector<std::string> pile4,
    int chosen_pile_index,  // note these start from 1
    int placement_index    // while these start from 0
) {
    // Combine the four piles back into a single deck, 
    // with the chosen pile in the specified position
    std::vector<std::string> new_deck = {};
    std::vector<std::vector<std::string>> unchosen_piles = {pile1, pile2, pile3, pile4};
    std::vector<std::string> chosen_pile = unchosen_piles[chosen_pile_index-1];
    // Remove chosen pile from all piles to get unchosen piles
    unchosen_piles.erase(unchosen_piles.begin() + chosen_pile_index - 1);

    // Now the placement_index is how many other piles go on top of the chosen one
    for (int i = 0; i < placement_index; i++) {
        std::vector<std::string> pile = unchosen_piles[i];
        new_deck.insert(new_deck.end(), pile.begin(), pile.end());
    }

    // Then place the chosen pile
    new_deck.insert(new_deck.end(), chosen_pile.begin(), chosen_pile.end());

    // And place the remaining unchosen piles
    for (int i = placement_index; i < 3; i++) {
        std::vector<std::string> pile = unchosen_piles[i];
        new_deck.insert(new_deck.end(), pile.begin(), pile.end());
    }
    return new_deck;
}

int check_input() {
    // Check if the input is actually 1, 2, 3 or 4, in 4 steps:
    // 1 read input as string, 
    // 2 check if convert to int possible, 
    // 3 check if convert to int is different form convert to double, 
    // 4 check 1-4 range
    int chosen_pile_index;
    std::string input;

    while (true) {
        std::cout << "\nEnter 1, 2, 3, or 4: ";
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
            if (chosen_pile_index >= 1 && chosen_pile_index <= 4) {
                break;  // valid input, exit the loop
            } else {
                std::cout << "Error: input must be 1, 2, 3, or 4.\n";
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

int check_input_favorite_number() {
    // Check if the input is actually between 1 and 16 in 4 steps:
    // 1 read input as string, 
    // 2 check if convert to int possible, 
    // 3 check if convert to int is different form convert to double, 
    // 4 check 1-4 range
    int chosen_pile_index;
    std::string input;

    while (true) {
        std::cout << "To start, please tell me your favorite number between 1 and 16: ";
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
            if (chosen_pile_index >= 1 && chosen_pile_index <= 16) {
                break;  // valid input, exit the loop
            } else {
                std::cout << "Error: input must be between 1 and 16.\n";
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
    // Get the favorite number
    int favorite_number = check_input_favorite_number();
    std::vector<int> indices = determine_indices(favorite_number);

    std::vector<std::string> deck = card_deck();
    std::cout << "\nNow think of a card from the following 16-card deck:\n";
    // Print 4 cards per row
    int i = 0;
    while (i < deck.size()) {
        std::cout << deck[i] << ", " << deck[i + 1] << ", " << deck[i + 2] << ", " << deck[i + 3] << std::endl;
        i += 4;
    }

    std::cout << "\nPress Enter when you are ready...";
    std::cin.ignore();  // Wait for user to press Enter

    // Shuffle the deck (randomize)
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(deck.begin(), deck.end(), gen);

    // Card pile rounds
    std::cout << "\nWe will now deal the cards into four piles, twice.\n";
    for (int round = 0; round < 2; round++) {
        piles current_piles = deal_into_piles(deck);
        std::vector<std::string> pile1 = std::get<0>(current_piles);
        std::vector<std::string> pile2 = std::get<1>(current_piles);
        std::vector<std::string> pile3 = std::get<2>(current_piles);
        std::vector<std::string> pile4 = std::get<3>(current_piles);

        std::cout << "\nRound " << (round + 1) << ": Which pile contains your card?\n";
        // Print headers with fixed width
        std::cout << std::left;  // left-align text
        std::cout << std::setw(20) << "Pile 1"
                  << std::setw(20) << "Pile 2"
                  << std::setw(20) << "Pile 3"
                  << std::setw(20) << "Pile 4" << std::endl;
        std::cout << std::setw(20) << "------"
                  << std::setw(20) << "------"
                  << std::setw(20) << "------"
                  << std::setw(20) << "------" << std::endl;

        // Iterate and print with fixed width
        for (size_t i = 0; i < pile1.size(); i++) {
            std::cout << std::setw(20) << pile1[i]
                      << std::setw(20) << pile2[i]
                      << std::setw(20) << pile3[i]
                      << std::setw(20) << pile4[i] << std::endl;
        }

        int chosen_pile_index = check_input();
        // Reset the deck for next round or to find the card
        int placement_index = indices[round];
        deck = combine_piles(pile1, pile2, pile3, pile4, chosen_pile_index, placement_index);
    }

    std::cout << "\nWe shall now use magic to determine your card..." << std::endl;
    std::cout << "We print the deck as it was assembled, and behold the card at the position of your favorite number " 
              << favorite_number << "..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));
    for (int i = 0; i < favorite_number; i++) {
        // Wait for half a second for dramatic effect
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout << i+1 << ": " << deck[i] << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "Thus your card is: " << deck[favorite_number-1] << "!" << std::endl;  // x-th card is at index x-1
    return 0;
}