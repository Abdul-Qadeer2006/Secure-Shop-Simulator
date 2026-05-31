#include "admin.h"

// Function definitions

bool loginAdmin() {
    char inputUsername[50], inputPassword[50];
    cout << "Enter admin username: ";
    cin >> inputUsername;
    cout << "Enter admin password: ";
    cin >> inputPassword;

    ifstream file("users.txt");
    char role[20], uname[50], pword[50];
    bool isLoggedIn = false;

    if (file.is_open()) {
        while (file >> role >> uname >> pword) {
            if (strcmp(role, "Admin") == 0 && strcmp(uname, inputUsername) == 0 && strcmp(pword, inputPassword) == 0) {
                isLoggedIn = true;
                break;
            }
        }
        file.close();
    }

    if (isLoggedIn) {
        cout << "Login successful!\n";
    } else {
        cout << "Invalid credentials.\n";
    }

    return isLoggedIn;
}

void adminDashboard() {
    int choice;
    do {
        cout << "\n--- Admin Dashboard ---\n";
        cout << "1. Add Users\n";
        
        cout << "2. Advance product management\n";
        cout << "3. Discount and Product\n";
        cout << "4. View Activity Logs\n";
        cout << "5. Generate Sales Reports\n";
        cout << "6.Audit Trail\n";
        cout << "7. Delete User\n";
        cout << "8. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addUser();
                break;
            case 2:
                advanceproductmanagement();
                break;
            case 3:
                discount_and_promotions();
                break;
            case 4:
                viewActivityLogs();
                break;
            case 5:
                generateSalesReports();
                break;
            case 6:
                audit_trail();
                break;
            case 7: 
                deleteUser(); 
            case 8:
                cout << "Logging out...\n";
                return;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 4);
}

void advanceproductmanagement(){
    cout<< "Feature coming soon !";
}
void discount_and_promotions(){
    cout<<"Feature coming soon !";
}
void audit_trail() {
    cout<<" Feature coming soon !";
}

void manageUsers() {
    cout << "Feature to manage users is under development.\n";
}

void viewActivityLogs() {
    ifstream file("activity_logs.txt");
    if (!file.is_open()) {
        cout << "Error opening activity logs.\n";
        return;
    }

    cout << "\n--- Activity Logs ---\n";
    char logEntry[200];
    while (file.getline(logEntry, 200)) {
        cout << logEntry << "\n";
    }
    file.close();
}

void generateSalesReports() {
    cout << "Feature to generate sales reports is under development.\n";
}
void addUser() {
    char role[20], username[50], password[50];
    cout << "Enter role (Customer/Employee/Admin): ";
    cin >> role;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ofstream file("users.txt", ios::app);
    if (file.is_open()) {
        file << role << " " << username << " " << password << "\n";
        file.close();
        cout << "User added successfully.\n";
    } else {
        cout << "Error saving user data.\n";
    }
}

void deleteUser() {
    char targetUsername[50];
    cout << "Enter the username to delete: ";
    cin >> targetUsername;

    ifstream file("users.txt");
    ofstream tempFile("users_temp.txt");
    char role[20], username[50], password[50];
    bool found = false;

    if (file.is_open() && tempFile.is_open()) {
        while (file >> role >> username >> password) {
            if (strcmp(username, targetUsername) != 0) {
                tempFile << role << "," << username << "," << password << "\n";
            } else {
                found = true;
            }
        }
        file.close();
        tempFile.close();

        if (found) {
            remove("users.txt");
            rename("users_temp.txt", "users.txt");
            cout << "User deleted successfully.\n";
        } else {
            cout << "User not found.\n";
        }
    } else {
        cout << "Error accessing files.\n";
    }
}