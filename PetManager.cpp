/*
 * ============================================================
 *  File: PetManager.cpp
 *  Purpose: Implementation of the PetManager class declared in
 *           PetManager.h. Contains all business logic: adding,
 *           viewing, searching, updating, deleting, adopting
 *           pets, and all file handling (save/load).
 * ============================================================
 */

#include "PetManager.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <ctime>
#include <iomanip>
#include <algorithm>
using namespace std;

// ------------------------------------------------------------
// Constructor
// Sets the file name used for permanent storage, and starts
// ID generation at 1 (updated after loading existing records).
// ------------------------------------------------------------
PetManager::PetManager(const string &fileName) {
    this->fileName = fileName;
    this->nextId = 1;
}

// ------------------------------------------------------------
// Function: getCurrentDate
// Purpose : Returns today's date as "YYYY-MM-DD" using <ctime>.
// ------------------------------------------------------------
string PetManager::getCurrentDate() const {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    ostringstream oss;
    oss << (1900 + ltm->tm_year) << "-"
        << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "-"
        << setw(2) << setfill('0') << ltm->tm_mday;
    return oss.str();
}

// ------------------------------------------------------------
// Function: findIndexById
// Purpose : Linear search through the vector for a pet with a
//           matching ID. Returns index, or -1 if not found.
// ------------------------------------------------------------
int PetManager::findIndexById(int id) const {
    for (size_t i = 0; i < pets.size(); i++) {
        if (pets[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ------------------------------------------------------------
// Function: loadFromFile
// Purpose : Reads every line from the data file (if it exists),
//           converts each line back into a Pet object using
//           Pet::fromFileString(), and stores it in the vector.
//           Also updates nextId so new pets don't clash with
//           IDs that were loaded from disk.
//           Wrapped in try-catch to handle any file/parsing errors.
// ------------------------------------------------------------
void PetManager::loadFromFile() {
    try {
        ifstream inFile(fileName.c_str());

        if (!inFile) {
            // File doesn't exist yet - this is normal on first run.
            cout << "No existing data file found. Starting fresh.\n";
            return;
        }

        string line;
        int maxId = 0;
        while (getline(inFile, line)) {
            if (line.empty()) continue;   // Skip blank lines
            Pet p = Pet::fromFileString(line);
            pets.push_back(p);
            if (p.getId() > maxId) {
                maxId = p.getId();
            }
        }
        inFile.close();
        nextId = maxId + 1;  // Ensure new pets get unique, increasing IDs

        cout << "Loaded " << pets.size() << " pet record(s) from file.\n";
    }
    catch (const exception &e) {
        cout << "Error while loading data file: " << e.what() << "\n";
    }
}

// ------------------------------------------------------------
// Function: saveToFile
// Purpose : Writes every Pet object currently in memory back
//           to the data file, overwriting old contents. This
//           keeps the file always in sync with the program's
//           in-memory state after every modification.
//           Wrapped in try-catch to handle file write errors.
// ------------------------------------------------------------
void PetManager::saveToFile() {
    try {
        ofstream outFile(fileName.c_str());

        if (!outFile) {
            throw runtime_error("Unable to open file for writing.");
        }

        for (const Pet &p : pets) {
            outFile << p.toFileString() << "\n";
        }

        outFile.close();
    }
    catch (const exception &e) {
        cout << "Error while saving data file: " << e.what() << "\n";
    }
}

// ------------------------------------------------------------
// Helper (local, file-scope): reads a validated integer from cin
// Keeps prompting until the user enters a valid integer.
// ------------------------------------------------------------
static int readValidInt(const string &prompt, int minVal = 0, int maxVal = 200) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < minVal || value > maxVal) {
            cin.clear();  // Reset the error flag on cin
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
            cout << "Invalid input. Please enter a number between "
                 << minVal << " and " << maxVal << ".\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// ------------------------------------------------------------
// Helper (local, file-scope): reads a validated double from cin
// ------------------------------------------------------------
static double readValidDouble(const string &prompt, double minVal = 0.0, double maxVal = 500.0) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < minVal || value > maxVal) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid weight value.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// ------------------------------------------------------------
// Helper (local, file-scope): reads a non-empty line of text
// ------------------------------------------------------------
static string readNonEmptyLine(const string &prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);

        if (value.empty()) {
            cout << "Input cannot be empty. Please try again.\n";
        } else {
            return value;
        }
    }
}

// ------------------------------------------------------------
// Helper (local, file-scope): reads a Yes/No answer and returns bool
// ------------------------------------------------------------
static bool readYesNo(const string &prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);

        // Convert to lowercase for easy comparison
        transform(value.begin(), value.end(), value.begin(), ::tolower);

        if (value == "y" || value == "yes") {
            return true;
        } else if (value == "n" || value == "no") {
            return false;
        } else {
            cout << "Please answer with Y/N.\n";
        }
    }
}

// ------------------------------------------------------------
// Function: addPet
// Purpose : Collects details of a new pet from the user, with
//           validation on every field, generates a unique ID
//           automatically, appends it to the vector, and saves
//           the updated list to file immediately.
// ------------------------------------------------------------
void PetManager::addPet() {
    cout << "\n===================== ADD NEW PET =====================\n";

    string name = readNonEmptyLine("Enter Pet Name       : ");

    cout << "Select Category:\n";
    cout << "  1. Dog\n  2. Cat\n  3. Bird\n  4. Rabbit\n  5. Fish\n  6. Other\n";
    int catChoice = readValidInt("Enter choice (1-6)   : ", 1, 6);
    string categories[] = {"Dog", "Cat", "Bird", "Rabbit", "Fish", "Other"};
    string category = categories[catChoice - 1];

    string breed = readNonEmptyLine("Enter Breed          : ");
    int age = readValidInt("Enter Age (years)    : ", 0, 100);

    string gender;
    while (true) {
        cout << "Enter Gender (M/F)   : ";
        getline(cin, gender);
        if (gender == "M" || gender == "m") { gender = "Male"; break; }
        if (gender == "F" || gender == "f") { gender = "Female"; break; }
        cout << "Invalid input. Please enter M or F.\n";
    }

    string color = readNonEmptyLine("Enter Color          : ");
    double weight = readValidDouble("Enter Weight (kg)    : ", 0.1, 500.0);
    bool vaccinated = readYesNo("Is Vaccinated? (Y/N) : ");
    string medicalHistory = readNonEmptyLine("Medical History (or 'None'): ");

    // ID is auto-generated - never entered manually, so duplicates are impossible
    int id = nextId++;
    string dateAdded = getCurrentDate();

    Pet newPet(id, name, category, breed, age, gender, color, weight,
               vaccinated, medicalHistory, false, dateAdded);

    pets.push_back(newPet);
    saveToFile();

    cout << "\nPet added successfully! Assigned Pet ID: " << id << "\n";
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: viewAllPets
// Purpose : Displays every pet currently stored in the system.
// ------------------------------------------------------------
void PetManager::viewAllPets() const {
    cout << "\n===================== ALL PETS =========================\n";

    if (pets.empty()) {
        cout << "No pet records found.\n";
    } else {
        for (const Pet &p : pets) {
            p.display();
        }
        cout << "Total pets: " << pets.size() << "\n";
    }
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: searchPetById
// Purpose : Prompts for a Pet ID and displays that pet's
//           details if found.
// ------------------------------------------------------------
void PetManager::searchPetById() const {
    cout << "\n=================== SEARCH PET =========================\n";
    int id = readValidInt("Enter Pet ID to search: ", 1, 1000000);

    int index = findIndexById(id);
    if (index == -1) {
        cout << "No pet found with ID " << id << ".\n";
    } else {
        cout << "Pet found:\n";
        pets[index].display();
    }
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: updatePet
// Purpose : Lets the admin update the editable fields of an
//           existing pet, identified by its ID. The ID itself
//           and Date Added are never changed.
// ------------------------------------------------------------
void PetManager::updatePet() {
    cout << "\n=================== UPDATE PET ==========================\n";
    int id = readValidInt("Enter Pet ID to update: ", 1, 1000000);

    int index = findIndexById(id);
    if (index == -1) {
        cout << "No pet found with ID " << id << ".\n";
        return;
    }

    cout << "Current details:\n";
    pets[index].display();

    cout << "\nEnter new details (Pet ID and Date Added cannot be changed):\n";

    string name = readNonEmptyLine("Enter Pet Name       : ");
    pets[index].setName(name);

    cout << "Select Category:\n";
    cout << "  1. Dog\n  2. Cat\n  3. Bird\n  4. Rabbit\n  5. Fish\n  6. Other\n";
    int catChoice = readValidInt("Enter choice (1-6)   : ", 1, 6);
    string categories[] = {"Dog", "Cat", "Bird", "Rabbit", "Fish", "Other"};
    pets[index].setCategory(categories[catChoice - 1]);

    pets[index].setBreed(readNonEmptyLine("Enter Breed          : "));
    pets[index].setAge(readValidInt("Enter Age (years)    : ", 0, 100));

    string gender;
    while (true) {
        cout << "Enter Gender (M/F)   : ";
        getline(cin, gender);
        if (gender == "M" || gender == "m") { gender = "Male"; break; }
        if (gender == "F" || gender == "f") { gender = "Female"; break; }
        cout << "Invalid input. Please enter M or F.\n";
    }
    pets[index].setGender(gender);

    pets[index].setColor(readNonEmptyLine("Enter Color          : "));
    pets[index].setWeight(readValidDouble("Enter Weight (kg)    : ", 0.1, 500.0));
    pets[index].setVaccinated(readYesNo("Is Vaccinated? (Y/N) : "));
    pets[index].setMedicalHistory(readNonEmptyLine("Medical History (or 'None'): "));

    saveToFile();
    cout << "\nPet record updated successfully!\n";
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: deletePet
// Purpose : Removes a pet record from the system permanently,
//           after asking for confirmation.
// ------------------------------------------------------------
void PetManager::deletePet() {
    cout << "\n=================== DELETE PET ==========================\n";
    int id = readValidInt("Enter Pet ID to delete: ", 1, 1000000);

    int index = findIndexById(id);
    if (index == -1) {
        cout << "No pet found with ID " << id << ".\n";
        return;
    }

    cout << "Pet to be deleted:\n";
    pets[index].display();

    bool confirm = readYesNo("Are you sure you want to delete this pet? (Y/N): ");
    if (confirm) {
        pets.erase(pets.begin() + index);
        saveToFile();
        cout << "Pet record deleted successfully.\n";
    } else {
        cout << "Deletion cancelled.\n";
    }
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: adoptPet
// Purpose : Marks a pet (chosen by ID) as adopted, provided it
//           hasn't already been adopted.
// ------------------------------------------------------------
void PetManager::adoptPet() {
    cout << "\n=================== ADOPT PET ===========================\n";
    int id = readValidInt("Enter Pet ID to adopt: ", 1, 1000000);

    int index = findIndexById(id);
    if (index == -1) {
        cout << "No pet found with ID " << id << ".\n";
        return;
    }

    if (pets[index].isAdopted()) {
        cout << "This pet has already been adopted.\n";
        return;
    }

    pets[index].setAdopted(true);
    saveToFile();

    cout << "Congratulations! Pet \"" << pets[index].getName()
         << "\" has been marked as adopted.\n";
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: viewAdoptedPets
// Purpose : Displays only the pets whose adoption status is true.
// ------------------------------------------------------------
void PetManager::viewAdoptedPets() const {
    cout << "\n=================== ADOPTED PETS ========================\n";

    bool found = false;
    for (const Pet &p : pets) {
        if (p.isAdopted()) {
            p.display();
            found = true;
        }
    }

    if (!found) {
        cout << "No pets have been adopted yet.\n";
    }
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: viewVaccinationStatus
// Purpose : Displays a simple table of every pet's vaccination
//           status (Yes/No).
// ------------------------------------------------------------
void PetManager::viewVaccinationStatus() const {
    cout << "\n================ VACCINATION STATUS =====================\n";

    if (pets.empty()) {
        cout << "No pet records found.\n";
    } else {
        cout << left << setw(8) << "ID" << setw(20) << "Name"
             << setw(15) << "Category" << "Vaccinated\n";
        cout << "---------------------------------------------------------\n";
        for (const Pet &p : pets) {
            cout << left << setw(8) << p.getId() << setw(20) << p.getName()
                 << setw(15) << p.getCategory()
                 << (p.isVaccinated() ? "Yes" : "No") << "\n";
        }
    }
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: viewMedicalHistory
// Purpose : Prompts for a Pet ID, then shows (and optionally
//           lets the admin update) that pet's medical history.
// ------------------------------------------------------------
void PetManager::viewMedicalHistory() const {
    cout << "\n================ MEDICAL HISTORY ========================\n";
    int id = readValidInt("Enter Pet ID: ", 1, 1000000);

    int index = findIndexById(id);
    if (index == -1) {
        cout << "No pet found with ID " << id << ".\n";
    } else {
        cout << "Pet Name        : " << pets[index].getName() << "\n";
        cout << "Medical History : " << pets[index].getMedicalHistory() << "\n";
    }
    cout << "=========================================================\n";
}

// ------------------------------------------------------------
// Function: viewPetCategories
// Purpose : Displays a count of pets grouped by category.
// ------------------------------------------------------------
void PetManager::viewPetCategories() const {
    cout << "\n================ PET CATEGORIES SUMMARY =================\n";

    if (pets.empty()) {
        cout << "No pet records found.\n";
        cout << "=========================================================\n";
        return;
    }

    // Simple category counting using parallel vectors
    vector<string> categoryNames;
    vector<int> categoryCounts;

    for (const Pet &p : pets) {
        bool found = false;
        for (size_t i = 0; i < categoryNames.size(); i++) {
            if (categoryNames[i] == p.getCategory()) {
                categoryCounts[i]++;
                found = true;
                break;
            }
        }
        if (!found) {
            categoryNames.push_back(p.getCategory());
            categoryCounts.push_back(1);
        }
    }

    for (size_t i = 0; i < categoryNames.size(); i++) {
        cout << left << setw(15) << categoryNames[i]
             << ": " << categoryCounts[i] << " pet(s)\n";
    }
    cout << "=========================================================\n";
}
