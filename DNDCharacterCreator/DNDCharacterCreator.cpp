#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include "Race.h"         
#include "PlayerClass.h"  
#include "Player.h"       

using namespace std;

// --- Global Constants & Data ---

// Constants for game data
const int NUM_RACES = 6;
// An array of Race OBJECTS
Race ALL_RACES[NUM_RACES];

const int NUM_CLASSES = 12;
// An array of PlayerClass OBJECTS
PlayerClass ALL_CLASSES[NUM_CLASSES];

const int NUM_STATS = 6;
const string STAT_NAMES[NUM_STATS] = { "Strength", "Dexterity", "Constitution", "Intelligence", "Wisdom", "Charisma" };


// A single array of Player objects.
const int MAX_PARTY_SIZE = 10;
Player playerParty[MAX_PARTY_SIZE];
int numPlayers = 0; // Tracks how many characters have been created

// Constant for the max menu choice
const int MAX_MENU_CHOICE = 6;

// --- Function Prototypes (Declarations) ---

/**
 * @brief (NEW) Initializes the ALL_RACES and ALL_CLASSES arrays
 * with their hard-coded data (bonuses, HP, etc.).
 */
void initializeGameData();

void displayMenu();
int getMenuChoice();
int getValidatedChoice(int maxChoice);
int rollStat();
void addNewCharacter();
void viewAllCharacters();
void clearInputBuffer();
void saveParty();
Race findRaceByName(const string& name);
PlayerClass findClassByName(const string& name);
void exportCharacterSheet();
void loadParty();

// --- Main Program ---
int main() {
    // Seed the random number generator ONCE at the start
    srand(static_cast<unsigned int>(time(0)));

    // Initialize our arrays of Race and PlayerClass objects
    initializeGameData();

    cout << "Welcome to the D&D 5e Character Creator!" << endl;
    cout << "------------------------------------------" << endl;

    int choice = 0;

    // Loop continues until the user chooses the Exit option
    while (choice != MAX_MENU_CHOICE) {

        //1. Display the menu
        displayMenu();

		//2. Get the user's choice
        choice = getMenuChoice();

		//3. Handle the choice with a switch statement
        switch (choice) {
        case 1:
            addNewCharacter();
            break;
        case 2:
            viewAllCharacters();
            break;
        case 3:
            saveParty(); 
            break;
        case 4:
            loadParty();
            break;
        case 5:
            exportCharacterSheet();
			break;
        case 6: 
            cout << "\nThank you for using the Character Creator. Goodbye!" << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    }
    return 0; // End of program
}

// --- Function Definitions (Implementations) ---

/**
 * @brief Initializes the global game data arrays.
 * This function runs once at the start of main().
 */
void initializeGameData() {
    // --- Initialize Races (Name, {STR, DEX, CON, INT, WIS, CHA}) ---
    // Note: Half-Elf has zero bonuses here because its +1 to two stats is handled in the
    // Player class logic after the user selects which stats to boost.

    // Index 0: Human
    int humanBonuses[6] = { 1, 1, 1, 1, 1, 1 };
    ALL_RACES[0] = Race("Human", humanBonuses);

    // Index 1: Elf
    int elfBonuses[6] = { 0, 2, 0, 0, 1, 0 };
    ALL_RACES[1] = Race("Elf", elfBonuses);

    // Index 2: Dwarf
    int dwarfBonuses[6] = { 0, 0, 2, 0, 0, 1 };
    ALL_RACES[2] = Race("Dwarf", dwarfBonuses);

    // Index 3: Halfling
    int halflingBonuses[6] = { 0, 2, 0, 0, 0, 1 };
    ALL_RACES[3] = Race("Halfling", halflingBonuses);

    // Index 4: Dragonborn
    int dragonbornBonuses[6] = { 2, 0, 0, 0, 0, 1 };
    ALL_RACES[4] = Race("Dragonborn", dragonbornBonuses);

    // Index 5: Half-Elf (Bonuses handled by special logic later)
    int halfElfBonuses[6] = { 0, 0, 0, 0, 0, 2 }; // Base +2 CHA bonus is kept here.
    ALL_RACES[5] = Race("Half-Elf", halfElfBonuses);

    // --- Initialize Classes (Name, BaseHP, PrimaryStatIndex, SecondaryStatIndex) ---
    // Primary/Secondary indices (0=STR, 1=DEX, 2=CON, 3=INT, 4=WIS, 5=CHA)

    // Index 0: Base HP 10 (d10 hit die)
    ALL_CLASSES[0] = PlayerClass("Fighter", 10, 0 /*STR*/, 2 /*CON*/);
    ALL_CLASSES[1] = PlayerClass("Paladin", 10, 0 /*STR*/, 5 /*CHA*/);
    ALL_CLASSES[2] = PlayerClass("Ranger", 10, 1 /*DEX*/, 4 /*WIS*/);

    // Index 3: Base HP 8 (d8 hit die)
    ALL_CLASSES[3] = PlayerClass("Cleric", 8, 4 /*WIS*/, 2 /*CON*/);
    ALL_CLASSES[4] = PlayerClass("Rogue", 8, 1 /*DEX*/, 3 /*INT*/);
    ALL_CLASSES[5] = PlayerClass("Monk", 8, 1 /*DEX*/, 4 /*WIS*/);
    ALL_CLASSES[6] = PlayerClass("Bard", 8, 5 /*CHA*/, 1 /*DEX*/);

    // Index 7: Base HP 6 (d6 hit die)
    ALL_CLASSES[7] = PlayerClass("Wizard", 6, 3 /*INT*/, 2 /*CON*/);
    ALL_CLASSES[8] = PlayerClass("Sorcerer", 6, 5 /*CHA*/, 2 /*CON*/);

    // Index 9: Base HP 12 (d12 hit die)
    ALL_CLASSES[9] = PlayerClass("Barbarian", 12, 0 /*STR*/, 2 /*CON*/);

    // Index 10: Base HP 8 (d8 hit die)
    ALL_CLASSES[10] = PlayerClass("Druid", 8, 4 /*WIS*/, 2 /*CON*/);

    // Index 11: Base HP 8 (d8 hit die)
    ALL_CLASSES[11] = PlayerClass("Warlock", 8, 5 /*CHA*/, 2 /*CON*/);
}


/**
 * @brief Displays the main menu to the user.
 */
void displayMenu() {
    cout << "\nMAIN MENU" << endl;
    cout << "1. Create New Character" << endl;
    cout << "2. View All Characters" << endl;
    cout << "3. Save Party to File" << endl;
    cout << "4. Load Party from File" << endl;
    cout << "5. Export Character Sheet" << endl;
    cout << "6. Exit" << endl;
    cout << "Please enter your choice (1-6): ";
}

/**
 * @brief Gets and validates a user's integer choice for the main menu.
 */
int getMenuChoice() {
    int choice = 0;
    cin >> choice;

	// Validate input
    while (cin.fail() || choice < 1 || choice > MAX_MENU_CHOICE) {
        clearInputBuffer();
        cout << "Invalid input. Please enter a number between 1 and " << MAX_MENU_CHOICE << ": ";
        cin >> choice;
    }

	// Clear any remaining input
    clearInputBuffer();
    return choice;
}

/**
 * @brief A generic, reusable function to get a validated integer choice.
 */
int getValidatedChoice(int maxChoice) {
    int choice = 0;
    cin >> choice;

	// Validate input
    while (cin.fail() || choice < 1 || choice > maxChoice) {
        clearInputBuffer();
        cout << "Invalid input. Please enter a number between 1 and " << maxChoice << ": ";
        cin >> choice;
    }

	// Clear any remaining input
    clearInputBuffer();
    return choice;
}

/**
 * @brief The main function for adding a new character.
 */
void addNewCharacter() {
    cout << "\n--- Create New Character ---" << endl;

	// Check if party is full
    if (numPlayers >= MAX_PARTY_SIZE) {
        cout << "The party is full! Cannot add more characters." << endl;
        return;
    }

    // --- 1. Get Name ---
    string name;
    cout << "Enter character name: ";
    getline(cin, name);

    // --- 2. Select Race ---
    cout << "\nSelect a Race:" << endl;
    for (int i = 0; i < NUM_RACES; ++i) {
        // We call the getName() method and the getBonusSummary() method
        cout << (i + 1) << ". " << ALL_RACES[i].getName()
            << " " << ALL_RACES[i].getBonusSummary() << endl;
    }
    cout << "Enter choice (1-" << NUM_RACES << "): ";
    int raceChoice = getValidatedChoice(NUM_RACES);
    // Get the actual Race object from the array
    Race selectedRace = ALL_RACES[raceChoice - 1];

    // --- 3. Select Class ---
    cout << "\nSelect a Class:" << endl;
    for (int i = 0; i < NUM_CLASSES; ++i) {
        // We call the getName() method on the PlayerClass object
        cout << (i + 1) << ". " << ALL_CLASSES[i].getName() << endl;
    }
    cout << "Enter choice (1-" << NUM_CLASSES << "): ";
    int classChoice = getValidatedChoice(NUM_CLASSES);
    // Get the actual PlayerClass object from the array
    PlayerClass selectedClass = ALL_CLASSES[classChoice - 1];

    // --- 4. Roll Stats ---
    cout << "\nRolling 6 ability scores (4d6 drop lowest)..." << endl;
    int rolledStats[NUM_STATS];
    for (int i = 0; i < NUM_STATS; ++i) {
        rolledStats[i] = rollStat();
    }

    // --- 5. Assign Stats ---
    cout << "\n--- Assign Ability Scores ---" << endl;
    int baseStats[NUM_STATS];
    bool rollUsed[NUM_STATS] = { false };


	// Loop through each stat to assign
    for (int i = 0; i < NUM_STATS; ++i) {
        cout << "\nAssigning score for " << STAT_NAMES[i] << ":" << endl;
        cout << "Available rolls: ";
        for (int j = 0; j < NUM_STATS; ++j) {
            if (!rollUsed[j]) {
                cout << rolledStats[j] << " ";
            }
        }
        cout << endl;

		// Get user input for which roll to assign
        int assignedRoll = 0;
        bool validAssignment = false;
        while (!validAssignment) {
            cout << "Enter the roll you want to assign: ";
            cin >> assignedRoll;

            if (cin.fail()) {
                clearInputBuffer();
                cout << "Invalid input. Please enter a number." << endl;
                continue;
            }

            for (int j = 0; j < NUM_STATS; ++j) {
                if (assignedRoll == rolledStats[j] && !rollUsed[j]) {
                    baseStats[i] = assignedRoll;
                    rollUsed[j] = true;
                    validAssignment = true;
                    break;
                }
            }

			// Error message if invalid
            if (!validAssignment) {
                cout << "Invalid entry. That roll is not available. Please try again." << endl;
            }
        }
    }

    // --- 6. Handle Special Racial Bonuses (e.g., Half-Elf) ---
    int bonus1Index = -1;
    int bonus2Index = -1;

    // Check if the selected race is "Half-Elf"
    if (selectedRace.getName() == "Half-Elf") {
        cout << "\n--- Half-Elf Flexible Ability Bonus ---" << endl;
        cout << "Half-Elves get to increase two different ability scores by +1 (in addition to +2 CHA)." << endl;

        // Use the selected class to suggest the best stats for the user
        int primaryStat = selectedClass.getPrimaryStatIndex();
        int secondaryStat = selectedClass.getSecondaryStatIndex();

        cout << "Based on your choice of " << selectedClass.getName() << ", your suggested primary stats are:" << endl;
        cout << "- " << STAT_NAMES[primaryStat] << endl;
        cout << "- " << STAT_NAMES[secondaryStat] << endl;

        // --- Select Bonus 1 ---
        cout << "\nSelect the FIRST ability score to increase by +1:" << endl;

        // Display options 0-5 (STR-CHA), excluding CHA (which already got +2)
        for (int i = 0; i < NUM_STATS; ++i) {
            if (i != 5) { // Skip CHA (index 5)
                cout << (i + 1) << ". " << STAT_NAMES[i] << endl;
            }
        }
        cout << "Enter choice (1-6, excluding 6-CHA): ";

        // We use an index of 0-4 (for STR, DEX, CON, INT, WIS), so max choice is 5.
        // The user input will be 1-5, which maps to index 0-4.
        // Note: The input 6 (CHA) is technically valid for getValidatedChoice(6), 
        // but we instruct the user to skip it. We'll manually validate here.

        bool validIndex1 = false;
        while (!validIndex1) {
            int input = getValidatedChoice(NUM_STATS); // Input 1-6
            bonus1Index = input - 1; // Maps 1->0, 2->1, etc.

            if (bonus1Index == 5) { // User chose CHA (index 5)
                cout << "Invalid choice. CHA already receives a +2 bonus. Please choose a different stat." << endl;
                // Force input buffer clear if needed, though getValidatedChoice already handles it.
            }
            else {
                validIndex1 = true;
            }
        }

        // --- Select Bonus 2 ---
        cout << "\nSelect the SECOND ability score to increase by +1:" << endl;

        // Display options 0-5, excluding CHA (5) and the previously chosen bonus1Index
        for (int i = 0; i < NUM_STATS; ++i) {
            if (i != 5 && i != bonus1Index) {
                cout << (i + 1) << ". " << STAT_NAMES[i] << endl;
            }
        }
        cout << "Enter choice: ";

        bool validIndex2 = false;
        while (!validIndex2) {
            int input = getValidatedChoice(NUM_STATS);
            bonus2Index = input - 1;

            if (bonus2Index == 5) { // Chose CHA
                cout << "Invalid choice. CHA already receives a +2 bonus." << endl;
            }
            else if (bonus2Index == bonus1Index) { // Chose same as first bonus
                cout << "Invalid choice. You must choose a DIFFERENT stat than the first one (" << STAT_NAMES[bonus1Index] << ")." << endl;
            }
            else {
                validIndex2 = true;
            }
        }

        // Apply the bonuses directly to the baseStats array BEFORE creating the Player object
        baseStats[bonus1Index] += 1;
        baseStats[bonus2Index] += 1;

        cout << "\nBonuses applied: " << STAT_NAMES[bonus1Index] << " +1, and " << STAT_NAMES[bonus2Index] << " +1." << endl;
    }
    // After this block, the baseStats array is FINAL and ready to be passed to the constructor.

    // --- 6. Save Character Data ---
    // We create a new Player object using the constructor.
    // The constructor handles ALL the complex logic (saving stats,
    // calculating final stats, calculating HP).
    playerParty[numPlayers] = Player(name, selectedRace, selectedClass, baseStats);

    numPlayers++; // Finally, increment the player count

    cout << "\nCharacter creation complete! " << name << " has been added to the party." << endl;
}

/**
 * @brief Displays the character sheets for all created characters.
 */
void viewAllCharacters() {
    cout << "\n--- View All Characters ---" << endl;

    if (numPlayers == 0) {
        cout << "No characters have been created yet." << endl;
        return;
    }


    // We loop through our array of Player objects and
    // tell each one to display itself.
    for (int i = 0; i < numPlayers; ++i) {
        playerParty[i].displayCharacterSheet();
    }
}

/**
 * @brief Simulates rolling 4 6-sided dice and dropping the lowest roll.
 */
int rollStat() {
    int rolls[4];
    int lowest = 7;
    int sum = 0;

    for (int i = 0; i < 4; ++i) {
        rolls[i] = (rand() % 6) + 1;
    }

    for (int i = 0; i < 4; ++i) {
        if (rolls[i] < lowest) {
            lowest = rolls[i];
        }
        sum += rolls[i];
    }
    return sum - lowest;
}

/**
 * @brief Clears any error flags on cin and discards the bad input.
 */
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

/**
 * @brief Saves the current playerParty array to a text file.
 */
void saveParty() {
    if (numPlayers == 0) {
        cout << "\nNothing to save. The party is empty." << endl;
        return;
    }

    // Open file for writing, overwriting previous content
    ofstream outFile("party.txt");

    if (outFile.is_open()) {
        // 1. Save the total number of characters first
        outFile << numPlayers << endl;

        // 2. Loop through each Player object and save its data
        for (int i = 0; i < numPlayers; ++i) {
            // Get the data needed to recreate the character
            string name = playerParty[i].getName();
            string raceName = playerParty[i].getRaceName();
            string className = playerParty[i].getClassName();
            const int* baseStats = playerParty[i].getBaseStats();

            // Save in a comma-separated format
            outFile << name << ","
                << raceName << ","
                << className << ",";

            // Save the 6 base stats
            for (int j = 0; j < 6; ++j) {
                outFile << baseStats[j] << (j == 5 ? "" : ",");
            }
            outFile << endl;
        }

        outFile.close();
        cout << "\nSuccessfully saved " << numPlayers << " characters to party.txt." << endl;
    }
    else {
        cout << "\nERROR: Unable to open file for saving." << endl;
    }
}

/**
 * @brief Finds a Race object by name in the global ALL_RACES array.
 * @return The matching Race object or a default Race() if not found.
 */
Race findRaceByName(const string& name) {
    for (int i = 0; i < NUM_RACES; ++i) {
        if (ALL_RACES[i].getName() == name) {
            return ALL_RACES[i];
        }
    }
    return Race(); // Return default uninitialized race
}

/**
 * @brief Finds a PlayerClass object by name in the global ALL_CLASSES array.
 * @return The matching PlayerClass object or a default PlayerClass() if not found.
 */
PlayerClass findClassByName(const string& name) {
    for (int i = 0; i < NUM_CLASSES; ++i) {
        if (ALL_CLASSES[i].getName() == name) {
            return ALL_CLASSES[i];
        }
    }
    return PlayerClass(); // Return default uninitialized class
}

/**
 * @brief Loads player data from a text file into the playerParty array.
 */
void loadParty() {
    // Reset party count before loading
    numPlayers = 0;

    ifstream inFile("party.txt");
    string line;

    if (inFile.is_open()) {
        // 1. Read the number of characters
        if (!(inFile >> numPlayers)) {
            cout << "\nERROR: party.txt is empty or corrupted." << endl;
            inFile.close();
            return;
        }
        // Consume the rest of the first line (the newline character)
        getline(inFile, line);

        // 2. Loop for each character we expect to load
        for (int i = 0; i < numPlayers; ++i) {
            if (!getline(inFile, line)) {
                // Unexpected end of file
                numPlayers = i; // Adjust the count to show successfully loaded characters
                cout << "\nWARNING: File ended early. Loaded " << numPlayers << " characters." << endl;
                break;
            }

            // Use a stringstream to parse the comma-separated line
            stringstream ss(line);
            string segment;
            string name, raceName, className;
            int baseStats[6];
            int statIndex = 0;

            // Read Name
            getline(ss, name, ',');
            // Read Race Name
            getline(ss, raceName, ',');
            // Read Class Name
            getline(ss, className, ',');

            // Read 6 Stats
            while (getline(ss, segment, ',') && statIndex < 6) {
                try {
                    baseStats[statIndex] = stoi(segment); // Convert string to int
                }
                catch (const std::exception& e) {
                    cerr << "Error converting stat: " << segment << " in line: " << line << endl;
                    baseStats[statIndex] = 10; // Use default value
                }
                statIndex++;
            }

            // 3. Reconstruct Objects
            Race loadedRace = findRaceByName(raceName);
            PlayerClass loadedClass = findClassByName(className);

            if (loadedRace.getName() == "None" || loadedClass.getName() == "None") {
                cout << "WARNING: Could not load character '" << name << "'. Race or Class data missing." << endl;
                numPlayers--; // Don't count this failed load
                continue;
            }

            // Create the new Player object using the constructor
            playerParty[i] = Player(name, loadedRace, loadedClass, baseStats);
        }

        inFile.close();
        cout << "\nSuccessfully loaded " << numPlayers << " characters from party.txt." << endl;
    }
    else {
        cout << "\nparty.txt not found. Starting with an empty party." << endl;
    }
}

/**
 * @brief Creates a formatted character sheet text file for a selected character.
 */
void exportCharacterSheet() {
    cout << "\n--- Export Character Sheet ---" << endl;

    if (numPlayers == 0) {
        cout << "No characters have been created to export." << endl;
        return;
    }

    cout << "Select a character to export:" << endl;
    for (int i = 0; i < numPlayers; ++i) {
        cout << (i + 1) << ". " << playerParty[i].getName() << endl;
    }
    cout << "Enter choice (1-" << numPlayers << "): ";

    // We reuse getValidatedChoice here, but we need to ensure the party isn't empty.
    int choice = getValidatedChoice(numPlayers);

    // Tell the chosen Player object to export itself
    playerParty[choice - 1].exportSheetToFile(); // NOTE: We need to define this!
}