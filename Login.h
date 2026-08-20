/*
 * ============================================================
 *  File: Login.h
 *  Purpose: Declaration of the Login class.
 *  The Login class handles Admin authentication before the
 *  user is allowed to access the main menu of the system.
 * ============================================================
 */

#ifndef LOGIN_H
#define LOGIN_H

#include <string>
using namespace std;

// ------------------------------------------------------------
// Class: Login
// Responsible ONLY for authenticating the Admin user.
// Keeping this separate from PetManager follows the
// Single Responsibility Principle (SRP) of OOP design.
// ------------------------------------------------------------
class Login {
private:
    string adminUsername;   // Stored admin username
    string adminPassword;   // Stored admin password

public:
    // Constructor - sets default admin credentials
    Login();

    // Prompts the user for username & password and verifies them.
    // Allows a limited number of attempts.
    // Returns true if authentication succeeds, false otherwise.
    bool authenticate();
};

#endif // LOGIN_H
