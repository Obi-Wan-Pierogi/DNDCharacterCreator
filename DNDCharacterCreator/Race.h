/*
 * Race.h
 *
 * This file defines the Race class, which holds data about
 * a character's race, including its name and ability score bonuses.
 */

#ifndef RACE_H
#define RACE_H

#include <string>

using namespace std;

class Race {
public:
    // Default constructor
    Race();

    // Parameterized constructor to set name and all 6 bonuses
    Race(string name, int bonuses[6]);

    // Getter for the race's name
    string getName();

    // Getter for a specific stat bonus by index
    // (0=STR, 1=DEX, 2=CON, 3=INT, 4=WIS, 5=CHA)
    int getStatBonus(int index);

    /**
    * @brief Returns a string detailing all 6 ability score bonuses (e.g., "[+2 DEX, +1 WIS]").
    */
    string getBonusSummary();

private:
    string name;
    int statBonuses[6]; // Array of 6 ability score bonuses
};

#endif // RACE_H

