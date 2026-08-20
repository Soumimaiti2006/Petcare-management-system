/*
 * ============================================================
 *  File: main.cpp
 *  Purpose: Entry point of the Pet Management System.
 *  Handles: Admin login, then displays the main menu in a loop
 *  and dispatches the user's choice to the appropriate
 *  PetManager function until the user chooses to Exit.
 * ============================================================
 */

#include <iostream>
#include <limits>
#include "Login.h"
#include "PetManager.h"
using namespace std;

// ------------------------------------------------------------
// Function: printMainMenu
// Purpose : Displays the main menu options in a clean,
//           professional format.
// ------------------------------------------------------------
void printMainMenu() {
    cout << "\n============================================================\n";
    cout << "                 PET MANAGEMENT SYSTEM - MAIN MENU          \n";
    cout << "============================================================\n";
    cout << " 1.  Add Pet\n";
    cout << " 2.  View All Pets\n";
    cout << " 3.  Search Pet by ID\n";
    cout << " 4.  Update Pet Details\n";
    cout << " 5.  Delete Pet\n";
    cout << " 6.  Adopt Pet\n";
    cout << " 7.  View Adopted Pets\n";
    cout << " 8.  Vaccination Status\n";
    cout << " 9.  Medical History\n";
    cout << "10.  Pet Categories Summary\n";
    cout << "11.  Exit\n";
    cout << "============================================================\n";
    cout << "Enter your choice (1-11): ";
}

// ------------------------------------------------------------
// Function: readMenuChoice
// Purpose : Reads the user's menu choice and validates that it
//           is a proper integer, handling invalid (non-numeric)
//           input gracefully without crashing the program.
// ------------------------------------------------------------
int readMenuChoice() {
    int choice;
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1; // Signals an invalid choice to the caller
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

// ------------------------------------------------------------
// Function: main
// Purpose : Program entry point. Performs admin login, loads
//           saved pet data, then runs the main menu loop.
// ------------------------------------------------------------
int main() {
    // Step 1: Admin Login
    Login login;
    if (!login.authenticate()) {
        cout << "Exiting program.\n";
        return 0;
    }

    // Step 2: Create the manager and load existing records from file
    PetManager manager("pets_data.txt");
    manager.loadFromFile();

    // Step 3: Main menu loop
    bool running = true;
    while (running) {
        printMainMenu();
        int choice = readMenuChoice();

        try {
            switch (choice) {
                case 1: manager.addPet(); break;
                case 2: manager.viewAllPets(); break;
                case 3: manager.searchPetById(); break;
                case 4: manager.updatePet(); break;
                case 5: manager.deletePet(); break;
                case 6: manager.adoptPet(); break;
                case 7: manager.viewAdoptedPets(); break;
                case 8: manager.viewVaccinationStatus(); break;
                case 9: manager.viewMedicalHistory(); break;
                case 10: manager.viewPetCategories(); break;
                case 11:
                    cout << "\nSaving data and exiting. Thank you for using the "
                            "Pet Management System!\n";
                    running = false;
                    break;
                default:
                    cout << "\nInvalid choice. Please enter a number between 1 and 11.\n";
            }
        }
        catch (const exception &e) {
            // Catches any unexpected runtime error so the whole
            // program does not crash; data on disk remains safe.
            cout << "An unexpected error occurred: " << e.what() << "\n";
        }
    }

    return 0;
}
