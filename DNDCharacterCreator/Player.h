/*
 * Player.h
 *
 * This file defines the main Player class.
 * It holds all information for a single character.
 * It uses composition, "having a" Race and a PlayerClass.
 * Based on the design doc: Player_Class_Design.md
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Race.h"         // Must include dependencies
#include "PlayerClass.h"  // Must include dependencies

using namespace std;

class Player {
public:
    // Parameterized constructor
    Player(string name, Race race, PlayerClass pClass, int stats[6]);

    // Default constructor (needed for array initialization)
    Player();

    // Prints a formatted summary of the character sheet to the console.
    void displayCharacterSheet();

    // --- NEW Getters for File I/O and External Access ---

    // Returns the character's name.
    string getName();

    // Returns the name of the character's race (calls Race::getName()).
    string getRaceName();

    // Returns the name of the character's class (calls PlayerClass::getName()).
    string getClassName();

    // Returns a pointer to the character's 6 base ability scores.
    const int* getBaseStats();

    /**
     * @brief Creates a formatted text file (.txt) for the character sheet.
     */
    void exportSheetToFile();

private:
    // Private helper function called by the constructor.
    // Calculates finalStats based on baseStats and racial bonuses.
    void calculateFinalStats();

    // Private helper function called by the constructor.
    // Calculates totalHitPoints based on class HP and CON modifier.
    void calculateHitPoints();

    // --- Private Data Attributes ---
    string name;
    int level;
    Race playerRace;           // A full Race object
    PlayerClass playerClass;   // A full PlayerClass object
    int baseStats[6];          // 0=STR, 1=DEX, 2=CON, 3=INT, 4=WIS, 5=CHA
    int finalStats[6];         // Base stats + racial bonuses
    int totalHitPoints;
};

#endif // PLAYER_H
