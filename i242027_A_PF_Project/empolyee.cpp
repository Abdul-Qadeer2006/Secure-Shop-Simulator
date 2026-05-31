#include "empolyee.h"
// Function definitions

bool loginEmployee() {
    char inputUsername[50], inputPassword[50];
    cout << "Enter employee username: ";
    cin >> inputUsername;
    cout << "Enter employee password: ";
    cin >> inputPassword;

    ifstream file("users.txt");
    char role[20], uname[50], pword[50];
    bool isLoggedIn = false;

    if (file.is_open()) {
        while (file >> role >> uname >> pword) {
            if (strcmp(role, "Employee") == 0 && strcmp(uname, inputUsername) == 0 && strcmp(pword, inputPassword) == 0) {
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

void employeeDashboard() {
    int choice;
    do {
        cout << "\n--- Employee Dashboard ---\n";
        cout << "1. Manage Support Requests\n";
        cout << "2. Manage Inventory\n";
        cout << "3. Restock Alerts\n";
        cout << "4. View Sales Performance\n";
        cout << "5. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                manageSupportRequests();
                break;
            case 2:
                manageInventory();
                break;
            case 3:
                restockAlerts();
                break;
            case 4:
                viewSalesPerformance();
                break;
            case 5:
                cout << "Logging out...\n";
                return;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);
}

void manageSupportRequests() {
    ifstream file("support.txt");
    if (!file.is_open()) {
        cout << "Error opening support requests file.\n";
        return;
    }

    cout << "\n--- Support Requests ---\n";
    char message[200];
    while (file.getline(message, 200)) {
        cout << "- " << message << "\n";
    }
    file.close();

    char response[200];
    cout << "Enter your response: ";
    cin.ignore();
    cin.getline(response, 200);

    ofstream responseFile("support_responses.txt", ios::app);
    if (responseFile.is_open()) {
        responseFile << "Response: " << response << "\n";
        responseFile.close();
        cout << "Response saved.\n";
    } else {
        cout << "Error saving response.\n";
    }
}

void manageInventory() {
    int choice;
    cout << "\n--- Inventory Management ---\n";
    cout << "1. Add New Product\n";
    cout << "2. Update Product\n";
    cout << "3. Delete Product\n";
    cout << "Enter your choice: ";
    cin >> choice;

    char productName[50], category[50];
    int price, quantity;

    if (choice == 1) {
        cout << "Enter product name: ";
        cin >> productName;
        cout << "Enter category: ";
        cin >> category;
        cout << "Enter price: ";
        cin >> price;
        cout << "Enter quantity: ";
        cin >> quantity;

        ofstream file("products.txt", ios::app);
        if (file.is_open()) {
            file << productName << " " << category << " " << price << " " << quantity << "\n";
            file.close();
            cout << "Product added successfully.\n";
        } else {
            cout << "Error updating inventory.\n";
        }
    } else if (choice == 2) {
        editProduct();
    } else if (choice == 3) {
       deleteProduct() ;
    } else {
        cout << "Invalid choice.\n";
    }
}

void restockAlerts() {
    ifstream file("products.txt");
    if (!file.is_open()) {
        cout << "Error opening products file.\n";
        return;
    }

    cout << "\n--- Low Stock Alerts ---\n";
    char productName[50], category[50];
    int price, quantity;

    while (file >> productName >> category >> price >> quantity) {
        if (quantity < 10) {
            cout << "Product: " << productName << " is low on stock (" << quantity << " left).\n";
        }
    }
    file.close();
}

void viewSalesPerformance() {
    ifstream file("orders.txt");
    if (!file.is_open()) {
        cout << "Error opening sales data.\n";
        return;
    }

    cout << "\n--- Sales Performance ---\n";
    char productName[50];
    int totalSales = 0;

    while (file >> productName) {
        totalSales++;
    }
    file.close();

    cout << "Total sales: " << totalSales << " products sold.\n";
}
void editProduct() {
    char targetProduct[50];
    cout << "Enter the product to edit: ";
    cin >> targetProduct;

    ifstream file("products.txt");
    ofstream tempFile("products_temp.txt");
    char productName[50], category[50];
    int price, quantity;
    bool found = false;

    if (file.is_open() && tempFile.is_open()) {
        while (file >> productName >> category >> price >> quantity) {
            if (strcmp(productName, targetProduct) == 0) {
                found = true;
                cout << "Enter new details - Name: ";
                cin >> productName;
                cout << "Category: ";
                cin >> category;
                cout << "Price: ";
                cin >> price;
                cout << "Quantity: ";
                cin >> quantity;
            }
            tempFile << productName << " " << category << " " << price << " " << quantity << "\n";
        }
        file.close();
        tempFile.close();

        if (found) {
            remove("products.txt");
            rename("products_temp.txt", "products.txt");
            cout << "Product updated successfully.\n";
        } else {
            cout << "Product not found.\n";
        }
    } else {
        cout << "Error accessing files.\n";
    }
}

void deleteProduct() {
    char targetProduct[50];
    cout << "Enter the product to delete: ";
    cin >> targetProduct;

    ifstream file("products.txt");
    ofstream tempFile("products_temp.txt");
    char productName[50], category[50];
    int price, quantity;
    bool found = false;

    if (file.is_open() && tempFile.is_open()) {
        while (file >> productName >> category >> price >> quantity) {
            if (strcmp(productName, targetProduct) != 0) {
                tempFile << productName << " " << category << " " << price << " " << quantity << "\n";
            } else {
                found = true;
            }
        }
        file.close();
        tempFile.close();

        if (found) {
            remove("products.txt");
            rename("products_temp.txt", "products.txt");
            cout << "Product deleted successfully.\n";
        } else {
            cout << "Product not found.\n";
        }
    } else {
        cout << "Error accessing files.\n";
    }
}