#include "metro.hpp"
#include <fstream>
#include <cstdlib> // for rand()

map<int, double> smart_cards;

void loadCards() {
    ifstream infile("smartcards.txt");
    if (!infile) return; // File doesn't exist yet, which is fine
    int id;
    double balance;
    while (infile >> id >> balance) {
        smart_cards[id] = balance;
    }
    infile.close();
}

void saveCards() {
    ofstream outfile("smartcards.txt");
    if (!outfile) {
        cout << RED_COL << "[!] Could not write to smartcards.txt\n" << RESET;
        return;
    }
    for (auto const& pair : smart_cards) {
        outfile << pair.first << " " << pair.second << "\n";
    }
    outfile.close();
}

int createCard() {
    int id;
    // Generate a random 4-digit ID that doesn't already exist
    do {
        id = 1000 + rand() % 9000;
    } while (smart_cards.count(id));
    
    smart_cards[id] = 0.0;
    saveCards();
    return id;
}

bool topUpCard(int id, double amount) {
    if (!smart_cards.count(id)) return false;
    smart_cards[id] += amount;
    saveCards();
    return true;
}

bool deductFare(int id, double amount) {
    if (!smart_cards.count(id)) return false;
    if (smart_cards[id] < amount) return false;
    smart_cards[id] -= amount;
    saveCards();
    return true;
}
