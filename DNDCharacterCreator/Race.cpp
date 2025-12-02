/*
 * Race.cpp
 *
 * This file implements the methods for the Race class.
 * Based on the design doc: Race_Class_Design.md
 */

#include "Race.h"
#include <string>
#include <sstream>

using namespace std;

// A helper array to map stat indices to their short names
const string STAT_SHORT_NAMES[6] = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };

// Default constructor
// Initializes to "None" with all bonuses as 0.
Race::Race() {
    name = "None";
    for (int i = 0; i < 6; ++i) {
        statBonuses[i] = 0;
    }
}

// Parameterized constructor
// Initializes with a given name and an array of 6 bonuses.
Race::Race(string name, int bonuses[6]) {
    this->name = name;
    // Loop to copy the contents of the bonuses array
    for (int i = 0; i < 6; ++i) {
        this->statBonuses[i] = bonuses[i];
    }
}

// Getter for the race's name
string Race::getName() {
    return name;
}

// Getter for a specific stat bonus by index
int Race::getStatBonus(int index) {
    // Basic check to prevent reading out of bounds
    if (index >= 0 && index < 6) {
        return statBonuses[index];
    }
    return 0; // Return 0 if index is invalid
}

// Returns a string summarizing all ability score bonuses
string Race::getBonusSummary() {
    // --- SPECIAL CASE: Half-Elf ---
    if (name == "Half-Elf") {
        return "[+2 CHA, +1 to two other stats of your choice]";
    }

    // --- GENERAL CASE (For all other races) ---
    stringstream ss;
    bool firstBonus = true;

	// Loop through all 6 stats
    for (int i = 0; i < 6; ++i) {
        if (statBonuses[i] != 0) {
            if (!firstBonus) {
                ss << ", ";
            }
            // Format the bonus as +2 or -1
            ss << (statBonuses[i] > 0 ? "+" : "") << statBonuses[i] << " " << STAT_SHORT_NAMES[i];
            firstBonus = false;
        }
    }

    if (firstBonus) {
        return "No specific score bonuses.";
    }

    return "[" + ss.str() + "]";
}