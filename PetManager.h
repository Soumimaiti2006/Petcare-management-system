/*
 * ============================================================
 *  File: PetManager.h
 *  Purpose: Declaration of the PetManager class.
 *  PetManager is the "engine" of the whole system. It stores
 *  all Pet objects in memory (in a vector), and provides every
 *  operation required by the menu: add, view, search, update,
 *  delete, adopt, view adopted, vaccination status, medical
 *  history, and file save/load.
 * ============================================================
 */

#ifndef PETMANAGER_H
#define PETMANAGER_H

#include <vector>
#include <string>
#include "Pet.h"
using namespace std;

// ------------------------------------------------------------
// Class: PetManager
// Manages the entire in-memory collection of Pet objects and
// keeps it synchronized with the data file on disk.
// ------------------------------------------------------------
class PetManager {
private:
    vector<Pet> pets;         // In-memory collection of all pets
    string fileName;          // Name of the file used for permanent storage
    int nextId;                // Counter used to auto-generate Pet IDs

    // Returns the current system date as a string (YYYY-MM-DD)
    string getCurrentDate() const;

    // Finds the index of a pet in the vector by its ID.
    // Returns -1 if not found. (Private helper function.)
    int findIndexById(int id) const;

public:
    // Constructor - takes the file name to use for storage
    PetManager(const string &fileName);

    // Loads all pet records from the file into memory.
    // Called automatically when the program starts.
    void loadFromFile();

    // Saves all pet records currently in memory back to the file.
    // Called after every add/update/delete/adopt operation.
    void saveToFile();

    // ---------------- Core Features ----------------

    // Adds a new pet after collecting details from the user.
    void addPet();

    // Displays all pets currently stored in the system.
    void viewAllPets() const;

    // Searches for a pet by its ID and displays its details.
    void searchPetById() const;

    // Updates the details of an existing pet (chosen by ID).
    void updatePet();

    // Deletes a pet record (chosen by ID) after confirmation.
    void deletePet();

    // Marks a pet as adopted (chosen by ID).
    void adoptPet();

    // Displays only the pets that have been adopted.
    void viewAdoptedPets() const;

    // Displays the vaccination status of all pets.
    void viewVaccinationStatus() const;

    // Displays / updates the medical history of a chosen pet.
    void viewMedicalHistory() const;

    // Displays a summary count of pets by category (Dog, Cat, etc.)
    void viewPetCategories() const;
};

#endif // PETMANAGER_H
