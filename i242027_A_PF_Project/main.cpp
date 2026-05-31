#include <iostream>
#include <fstream>

#include <cstdlib> // For rand()
#include <ctime>   // For seeding random generator
#include "customer.h"
#include "empolyee.h"
#include "admin.h"

using namespace std;

char** roles = nullptr;       // Array of pointers to roles
char** usernames = nullptr;   // Array of pointers to usernames
char** passwords = nullptr;   // Array of pointers to passwords
int userCount = 0;            // Number of users
int userCapacity = 5;         // Initial capacity for user arrays

// Function to initialize the user arrays
void initializeUsers() {
    roles = new char*[userCapacity];
    usernames = new char*[userCapacity];
    passwords = new char*[userCapacity];

    for (int i = 0; i < userCapacity; i++) {
        roles[i] = nullptr;
        usernames[i] = nullptr;
        passwords[i] = nullptr;
    }
}

// Function to resize user arrays if capacity is exceeded
void resizeUsers() {
    int newCapacity = userCapacity * 2;

    char** newRoles = new char*[newCapacity];
    char** newUsernames = new char*[newCapacity];
    char** newPasswords = new char*[newCapacity];

    for (int i = 0; i < userCount; i++) {
        newRoles[i] = roles[i];
        newUsernames[i] = usernames[i];
        newPasswords[i] = passwords[i];
    }

    for (int i = userCount; i < newCapacity; i++) {
        newRoles[i] = nullptr;
        newUsernames[i] = nullptr;
        newPasswords[i] = nullptr;
    }

    delete[] roles;
    delete[] usernames;
    delete[] passwords;

    roles = newRoles;
    usernames = newUsernames;
    passwords = newPasswords;

    userCapacity = newCapacity;
}

// Function to load users from a file
void loadUsers() {
    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "Error: Unable to open users file.\n";
        return;
    }

    while (!file.eof()) {
        if (userCount == userCapacity) {
            resizeUsers();
        }

        char tempRole[20], tempUsername[50], tempPassword[50];
        file >> tempRole >> tempUsername >> tempPassword;

        if (file.eof()) break;

        roles[userCount] = new char[strlen(tempRole) + 1];
        usernames[userCount] = new char[strlen(tempUsername) + 1];
        passwords[userCount] = new char[strlen(tempPassword) + 1];

        strcpy(roles[userCount], tempRole);
        strcpy(usernames[userCount], tempUsername);
        strcpy(passwords[userCount], tempPassword);

        userCount++;
    }

    file.close();
}

// Function to save users to a file
void saveUsers() {
    ofstream file("users.txt");
    if (!file.is_open()) {
        cout << "Error: Unable to save users file.\n";
        return;
    }

    for (int i = 0; i < userCount; i++) {
        file << roles[i] << " " << usernames[i] << " " << passwords[i] << "\n";
    }

    file.close();
}

// Function to register a user
void registerUser(const char* role) {
    char username[50], password[50];
    cout << "\n--- " << role << " Registration ---\n";
    cout << "Enter username: ";
    cin >> username;

    for (int i = 0; i < userCount; i++) {
        if (strcmp(usernames[i], username) == 0) {
            cout << "Username already exists. Try a different one.\n";
            return;
        }
    }

    cout << "Enter password: ";
    cin >> password;

    if (userCount == userCapacity) {
        resizeUsers();
    }

    roles[userCount] = new char[strlen(role) + 1];
    usernames[userCount] = new char[strlen(username) + 1];
    passwords[userCount] = new char[strlen(password) + 1];

    strcpy(roles[userCount], role);
    strcpy(usernames[userCount], username);
    strcpy(passwords[userCount], password);

    userCount++;
    saveUsers();

    cout << role << " registered successfully!\n";
}

// Function for user login
bool loginUser(const char* role) {
    char username[50], password[50];
    cout << "\n--- " << role << " Login ---\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    for (int i = 0; i < userCount; i++) {
        if (strcmp(roles[i], role) == 0 &&
            strcmp(usernames[i], username) == 0 &&
            strcmp(passwords[i], password) == 0) {
            cout << "Login successful!\n";
            return true;
        }
    }

    cout << "Invalid username or password.\n";
    return false;
}

// Admin login with 2FA
bool adminLogin() {
    if (!loginUser("Admin")) {
        return false;
    }

    cout << "Initiating Two-Factor Authentication (2FA)...\n";

    srand(time(0));
    int otp = rand() % 10000; // Generate a 4-digit OTP
    cout << "Your One-Time Password (OTP) is: " << otp << "\n";

    int enteredOtp;
    cout << "Enter the OTP: ";
    cin >> enteredOtp;

    if (enteredOtp == otp) {
        cout << "2FA successful! Welcome, Admin.\n";
        return true;
    } else {
        cout << "Invalid OTP. Login failed.\n";
        return false;
    }
}

// Menu display
void showMenu() {
    cout << "\n--- SecureShop ---\n";
    cout << "1. Customer Registration\n";
    cout << "2. Employee Registration\n";
    cout << "3. Admin Registration\n";
    cout << "4. Customer Login\n";
    cout << "5. Employee Login\n";
    cout << "6. Admin Login\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    initializeUsers();
    loadUsers();

    int choice;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser("Customer");
                break;
            case 2:
                registerUser("Employee");
                break;
            case 3:
                registerUser("Admin");
                break;
            case 4:
                if (loginUser("Customer")) {
                    customerDashboard();
                }
                break;
            case 5:
                if (loginUser("Employee")) {
                    employeeDashboard();
                }
                break;
            case 6:
                if (adminLogin()) {
                    adminDashboard();
                }
                break;
            case 7:
                cout << "Exiting SecureShop. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 7);

    // Cleanup dynamic memory
    for (int i = 0; i < userCount; i++) {
        delete[] roles[i];
        delete[] usernames[i];
        delete[] passwords[i];
    }
    delete[] roles;
    delete[] usernames;
    delete[] passwords;

    return 0;
}
