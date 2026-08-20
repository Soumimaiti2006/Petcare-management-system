/*
 * ============================================================
 *  File: Pet.h
 *  Purpose: Declaration of the Pet class.
 *  The Pet class represents a single pet record with all its
 *  attributes (ID, Name, Category, Breed, Age, etc.)
 *  It also provides functions to convert the object to/from
 *  a text line so it can be saved to and loaded from a file.
 * ============================================================
 */

#ifndef PET_H
#define PET_H

#include <string>
using namespace std;

// ------------------------------------------------------------
// Class: Pet
// Represents one pet record in the Pet Management System.
// Encapsulates all data members as private and exposes
// getters/setters (public interface) - core OOP principle.
// ------------------------------------------------------------
class Pet {
private:
    int id;                     // Auto-generated unique Pet ID
    string name;                // Pet name
    string category;            // Dog, Cat, Bird, Rabbit, Fish, etc.
    string breed;                // Breed of the pet
    int age;                     // Age in years
    string gender;               // Male / Female
    string color;                // Pet color
    double weight;                // Weight in kg
    bool vaccinated;              // true = Yes, false = No
    string medicalHistory;        // Medical notes / history
    bool adopted;                  // true = Adopted, false = Available
    string dateAdded;              // Date the record was created

public:
    // Default constructor
    Pet();

    // Parameterized constructor - used when adding a new pet
    Pet(int id, string name, string category, string breed, int age,
        string gender, string color, double weight, bool vaccinated,
        string medicalHistory, bool adopted, string dateAdded);

    // ---------------- Getters ----------------
    int getId() const;
    string getName() const;
    string getCategory() const;
    string getBreed() const;
    int getAge() const;
    string getGender() const;
    string getColor() const;
    double getWeight() const;
    bool isVaccinated() const;
    string getMedicalHistory() const;
    bool isAdopted() const;
    string getDateAdded() const;

    // ---------------- Setters ----------------
    void setName(const string &name);
    void setCategory(const string &category);
    void setBreed(const string &breed);
    void setAge(int age);
    void setGender(const string &gender);
    void setColor(const string &color);
    void setWeight(double weight);
    void setVaccinated(bool vaccinated);
    void setMedicalHistory(const string &medicalHistory);
    void setAdopted(bool adopted);

    // Displays the pet details in a formatted, readable way
    void display() const;

    // Converts the pet object into a single delimited line of text
    // (used for saving into the file). Fields are separated by '|'
    string toFileString() const;

    // Creates a Pet object by parsing a delimited line of text
    // (used for loading from the file).
    static Pet fromFileString(const string &line);
};

#endif // PET_H
