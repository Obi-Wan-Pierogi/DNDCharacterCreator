/*
 * Player.cpp
 *
 * This file implements the methods for the Player class.
 */

#include "Player.h"
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// A helper array to make printing stats easier
const string STAT_NAMES_PLAYER[6] = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };

// Default constructor
// This is necessary so we can create an array of Player objects
// (e.g., Player playerParty[10];) before they are fully initialized.
Player::Player() {
    name = "UNINITIALIZED";
    level = 0;
    // The playerRace and playerClass objects will
    // be set to their own default values.
    for (int i = 0; i < 6; ++i) {
        baseStats[i] = 0;
        finalStats[i] = 0;
    }
    totalHitPoints = 0;
}

// Parameterized constructor
Player::Player(string name, Race race, PlayerClass pClass, int stats[6])
  : name(name),         // Initialize name
    level(1),           // Initialize level to 1
    playerRace(race),   // Initialize the playerRace object
    playerClass(pClass) // Initialize the playerClass object
{
    // Copy the incoming stats array into our private baseStats array
    for (int i = 0; i < 6; ++i) {
        this->baseStats[i] = stats[i];
    }

    // Call private helpers immediately, as specified in the design
    calculateFinalStats();
    calculateHitPoints();
}

// Prints a formatted summary of the character
void Player::displayCharacterSheet() {
    cout << "----------------------------------------" << endl;
    cout << "CHARACTER SHEET" << endl;
    cout << "----------------------------------------" << endl;
    cout << "Name:    " << name << endl;
    cout << "Level:   " << level << endl;
    cout << "Race:    " << playerRace.getName() << endl;
    cout << "Class:   " << playerClass.getName() << endl;
    cout << endl;
    cout << "Total HP: " << totalHitPoints << endl;
    cout << endl;
    cout << "ABILITY SCORES" << endl;

    // Loop and display all 6 final stats
    for (int i = 0; i < 6; ++i) {
        // We use finalStats[i] here, which includes racial bonuses
        cout << STAT_NAMES_PLAYER[i] << ":      " << finalStats[i] << endl;
    }
    cout << "----------------------------------------" << endl;
}

// Implementation of exportSheetToFile()
void Player::exportSheetToFile() {
    // Construct the filename (e.g., CharacterSheet_Gimli.txt)
    string filename = "CharacterSheet_" + name + ".txt";
    ofstream outFile(filename);

    if (outFile.is_open()) {
        outFile << "========================================" << endl;
        outFile << "D&D 5E CHARACTER SHEET: " << name << endl;
        outFile << "========================================" << endl;
        outFile << "Level:   " << level << endl;
        outFile << "Race:    " << playerRace.getName() << endl;
        outFile << "Class:   " << playerClass.getName() << endl;
        outFile << "Total HP: " << totalHitPoints << endl;
        outFile << "----------------------------------------" << endl;
        outFile << "ABILITY SCORES (Base + Race Bonus)" << endl;

        // Loop and display all 6 final stats
        for (int i = 0; i < 6; ++i) {
            // We use finalStats[i] here, which includes racial bonuses
            outFile << STAT_NAMES_PLAYER[i] << ":      " << finalStats[i]
                << " (Mod: " << (finalStats[i] - 10) / 2 << ")" << endl;
        }
        outFile << "----------------------------------------" << endl;

        outFile.close();
        cout << "Successfully exported character sheet to: " << filename << endl;
    }
    else {
        cout << "ERROR: Could not open file to export sheet." << endl;
    }
}

// Private helper to calculate final stats
void Player::calculateFinalStats() {
    // Loop 6 times (for STR, DEX, CON, INT, WIS, CHA)
    for (int i = 0; i < 6; ++i) {
        // finalStats = baseStats + racial bonus
        finalStats[i] = baseStats[i] + playerRace.getStatBonus(i);
    }
}

// Private helper to calculate hit points
void Player::calculateHitPoints() {
    // Per D&D 5e rules, the ability modifier is (score - 10) / 2
    // We use finalStats[2] because that is CON (STR=0, DEX=1, CON=2)
    int conModifier = (finalStats[2] - 10) / 2;

    // At level 1, HP is base HP from class + CON modifier
    totalHitPoints = playerClass.getBaseHP() + conModifier;

    // Ensure HP is at least 1, just in case
    if (totalHitPoints < 1) {
        totalHitPoints = 1;
    }
}

// Getter for I/O
string Player::getName() {
    return name;
}

// Getter for I/O
string Player::getRaceName() {
    // Calls the getter on the composed object
    return playerRace.getName();
}

// Getter for I/O
string Player::getClassName() {
    // Calls the getter on the composed object
    return playerClass.getName();
}

// Getter for I/O
const int* Player::getBaseStats() {
    // Returns a pointer to the start of the private array
    return baseStats;
}