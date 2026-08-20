/*
 * ============================================================
 *  File: Login.cpp
 *  Purpose: Implementation of the Login class declared in
 *           Login.h. Handles simple Admin authentication.
 * ============================================================
 */

#include "Login.h"
#include <iostream>
#include <limits>
using namespace std;

// Constructor: sets the hard-coded admin credentials.
// (In a larger project these could be read from an encrypted file.)
Login::Login() {
    adminUsername = "admin";
    adminPassword = "admin123";
}

// ------------------------------------------------------------
// Function: authenticate
// Purpose : Asks the user to enter a username and password,
//           and compares them with the stored admin credentials.
//           The user gets up to 3 attempts before being locked out.
// Returns : true  -> login successful
//           false -> login failed after max attempts
// ------------------------------------------------------------
bool Login::authenticate() {
    const int MAX_ATTEMPTS = 3;
    string enteredUser, enteredPass;

    cout << "======================================================\n";
    cout << "           PET MANAGEMENT SYSTEM - ADMIN LOGIN         \n";
    cout << "======================================================\n";

    for (int attempt = 1; attempt <= MAX_ATTEMPTS; attempt++) {
        cout << "\nAttempt " << attempt << " of " << MAX_ATTEMPTS << "\n";
        cout << "Enter Username : ";
        cin >> enteredUser;
        cout << "Enter Password : ";
        cin >> enteredPass;

        if (enteredUser == adminUsername && enteredPass == adminPassword) {
            cout << "\nLogin successful! Welcome, Admin.\n";
            // Clear any leftover input in the buffer before returning
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return true;
        } else {
            cout << "Invalid username or password. Please try again.\n";
        }
    }

    cout << "\nToo many failed attempts. Access denied.\n";
    return false;
}
