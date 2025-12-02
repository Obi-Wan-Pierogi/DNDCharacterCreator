/*
 * PlayerClass.cpp
 *
 * This file implements the methods for the PlayerClass class.
 */

#include "PlayerClass.h"
#include <string>

using namespace std;

// Default constructor
// Initializes to "None" with 0 base HP.
PlayerClass::PlayerClass() {
    name = "None";
    baseHitPoints = 0;
    primaryStatIndex = -1; // -1 indicates uninitialized/not applicable
    secondaryStatIndex = -1;
}

// Parameterized constructor
PlayerClass::PlayerClass(string name, int hp, int primaryStatIndex, int secondaryStatIndex) {
    this->name = name;
    this->baseHitPoints = hp;
    this->primaryStatIndex = primaryStatIndex;
    this->secondaryStatIndex = secondaryStatIndex;
}

// Getter for the class name
string PlayerClass::getName() {
    return name;
}

// Getter for the base hit points
int PlayerClass::getBaseHP() {
    return baseHitPoints;
}

// Getter for primary stat index
int PlayerClass::getPrimaryStatIndex() {
    return primaryStatIndex;
}

// Getter for secondary stat index
int PlayerClass::getSecondaryStatIndex() {
    return secondaryStatIndex;
}