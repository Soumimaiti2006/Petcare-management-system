/*
 * ============================================================
 *  File: Pet.cpp
 *  Purpose: Implementation of the Pet class declared in Pet.h
 * ============================================================
 */

#include "Pet.h"
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

// ---------------- Constructors ----------------

// Default constructor - initializes all fields with safe defaults
Pet::Pet() {
    id = 0;
    name = "";
    category = "";
    breed = "";
    age = 0;
    gender = "";
    color = "";
    weight = 0.0;
    vaccinated = false;
    medicalHistory = "None";
    adopted = false;
    dateAdded = "";
}

// Parameterized constructor - sets every field from arguments
Pet::Pet(int id, string name, string category, string breed, int age,
         string gender, string color, double weight, bool vaccinated,
         string medicalHistory, bool adopted, string dateAdded) {
    this->id = id;
    this->name = name;
    this->category = category;
    this->breed = breed;
    this->age = age;
    this->gender = gender;
    this->color = color;
    this->weight = weight;
    this->vaccinated = vaccinated;
    this->medicalHistory = medicalHistory;
    this->adopted = adopted;
    this->dateAdded = dateAdded;
}

// ---------------- Getters ----------------
int Pet::getId() const { return id; }
string Pet::getName() const { return name; }
string Pet::getCategory() const { return category; }
string Pet::getBreed() const { return breed; }
int Pet::getAge() const { return age; }
string Pet::getGender() const { return gender; }
string Pet::getColor() const { return color; }
double Pet::getWeight() const { return weight; }
bool Pet::isVaccinated() const { return vaccinated; }
string Pet::getMedicalHistory() const { return medicalHistory; }
bool Pet::isAdopted() const { return adopted; }
string Pet::getDateAdded() const { return dateAdded; }

// ---------------- Setters ----------------
void Pet::setName(const string &name) { this->name = name; }
void Pet::setCategory(const string &category) { this->category = category; }
void Pet::setBreed(const string &breed) { this->breed = breed; }
void Pet::setAge(int age) { this->age = age; }
void Pet::setGender(const string &gender) { this->gender = gender; }
void Pet::setColor(const string &color) { this->color = color; }
void Pet::setWeight(double weight) { this->weight = weight; }
void Pet::setVaccinated(bool vaccinated) { this->vaccinated = vaccinated; }
void Pet::setMedicalHistory(const string &medicalHistory) { this->medicalHistory = medicalHistory; }
void Pet::setAdopted(bool adopted) { this->adopted = adopted; }

// ------------------------------------------------------------
// Function: display
// Purpose : Prints all details of a pet in a neat, formatted
//           block. Used by "View All Pets" and "Search Pet".
// ------------------------------------------------------------
void Pet::display() const {
    cout << "----------------------------------------------------\n";
    cout << "Pet ID          : " << id << "\n";
    cout << "Name            : " << name << "\n";
    cout << "Category        : " << category << "\n";
    cout << "Breed           : " << breed << "\n";
    cout << "Age             : " << age << " year(s)\n";
    cout << "Gender          : " << gender << "\n";
    cout << "Color           : " << color << "\n";
    cout << "Weight          : " << weight << " kg\n";
    cout << "Vaccinated      : " << (vaccinated ? "Yes" : "No") << "\n";
    cout << "Medical History : " << medicalHistory << "\n";
    cout << "Adoption Status : " << (adopted ? "Adopted" : "Available") << "\n";
    cout << "Date Added      : " << dateAdded << "\n";
    cout << "----------------------------------------------------\n";
}

// ------------------------------------------------------------
// Function: toFileString
// Purpose : Serializes the Pet object into one line of text
//           with '|' as a field separator, so it can be
//           written into the data file (permanent storage).
// ------------------------------------------------------------
string Pet::toFileString() const {
    ostringstream oss;
    oss << id << "|" << name << "|" << category << "|" << breed << "|"
        << age << "|" << gender << "|" << color << "|" << weight << "|"
        << (vaccinated ? 1 : 0) << "|" << medicalHistory << "|"
        << (adopted ? 1 : 0) << "|" << dateAdded;
    return oss.str();
}

// ------------------------------------------------------------
// Function: fromFileString
// Purpose : Parses one '|' delimited line (read from the file)
//           and reconstructs a Pet object from it.
//           This is how records are LOADED back into memory.
// ------------------------------------------------------------
Pet Pet::fromFileString(const string &line) {
    vector<string> tokens;
    stringstream ss(line);
    string token;

    // Split the line by '|'
    while (getline(ss, token, '|')) {
        tokens.push_back(token);
    }

    // Safety: if the line is malformed, return a blank Pet
    if (tokens.size() < 12) {
        return Pet();
    }

    int id = stoi(tokens[0]);
    string name = tokens[1];
    string category = tokens[2];
    string breed = tokens[3];
    int age = stoi(tokens[4]);
    string gender = tokens[5];
    string color = tokens[6];
    double weight = stod(tokens[7]);
    bool vaccinated = (tokens[8] == "1");
    string medicalHistory = tokens[9];
    bool adopted = (tokens[10] == "1");
    string dateAdded = tokens[11];

    return Pet(id, name, category, breed, age, gender, color, weight,
               vaccinated, medicalHistory, adopted, dateAdded);
}
