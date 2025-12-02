/*
 * PlayerClass.h
 *
 * This file defines the PlayerClass class.
 * This is a data-holding class that represents a character's class,
 * like "Fighter" or "Wizard", and its base HP.
 */

#ifndef PLAYERCLASS_H
#define PLAYERCLASS_H

#include <string>

using namespace std;

class PlayerClass {
public:
    // Default constructor
    PlayerClass();

    // Parameterized constructor
	// Updated: Now takes primaryStatIndex and secondaryStatIndex
    PlayerClass(string name, int hp, int primaryStatIndex, int secondaryStatIndex);

    // Getter for the class name
    string getName();

    // Getter for the base hit points
    int getBaseHP();

    // NEW: Getters for primary and secondary stats (0-5 index)
    int getPrimaryStatIndex();
    int getSecondaryStatIndex();

private:
    string name;
    int baseHitPoints; // Starting HP for the class

    int primaryStatIndex;   // e.g., STR=0 for Fighter
    int secondaryStatIndex; // e.g., CON=2 for Fighter
};

#endif // PLAYERCLASS_H
