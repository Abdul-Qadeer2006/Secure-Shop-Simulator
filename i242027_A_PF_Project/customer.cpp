// customer.cpp
#include "customer.h"

using namespace std;

// Define cart and cartCount directly here
char cart[MAX_PRODUCTS][50];  // Array to store product names in the cart
int cartCount = 0;  // Keep track of the number of items in the cart

// Function implementations

void registerCustomer() {
    char username[50], password[50];
    cout << "Enter a username: ";
    cin >> username;
    cout << "Enter a password: ";
    cin >> password;

    ofstream file("users.txt", ios::app);
    if (file.is_open()) {
        file << "Customer," << username << "," << password << "\n";
        file.close();
        cout << "Registration successful!\n";
    } else {
        cout << "Error saving user data.\n";
    }
}

bool loginCustomer() {
    char inputUsername[50], inputPassword[50];
    cout << "Enter username: ";
    cin >> inputUsername;
    cout << "Enter password: ";
    cin >> inputPassword;

    ifstream file("users.txt");
    char role[20], uname[50], pword[50];
    bool isLoggedIn = false;

    if (file.is_open()) {
        while (file >> role >> uname >> pword) {
            if (strcmp(role, "Customer") == 0 && strcmp(uname, inputUsername) == 0 && strcmp(pword, inputPassword) == 0) {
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

void customerDashboard() {
    int choice;
    do {
        cout << "\n--- Customer Dashboard ---\n";
        cout << "1. Browse Products\n";
        cout << "2. View Cart\n";
        cout << "3. Checkout\n";
        cout << "4. Whishlist\n";
        cout << "5. View Order History\n";
        cout << "6. Submit Support Request\n";
       
        cout << "7. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                browseProducts();
                break;
            case 2:
                viewCart();
                break;
            case 3:
                checkout();
                break;
            case 4:
                whishlist();
            case 5:
                viewOrderHistory();
                break;
            case 6:
                submitSupportRequest();
                break;
            case 7:
                cout << "Logging out...\n";
                return;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);
}
void whishlist(){
    cout << "feature coming soon !\n";
}
void browseProducts() {
    ifstream file("products.txt");
    if (!file.is_open()) {
        cout << "Error opening products file.\n";
        return;
    }

    char productName[50], category[50];
    int price, quantity;

    cout << "\n--- Product Catalog ---\n";
    while (file >> productName >> category >> price >> quantity) {
        cout << "Product: " << productName << ", Category: " << category 
             << ", Price: $" << price << ", Stock: " << quantity << "\n";
    }
    file.close();

    int choice;
    cout << "1. Add a product to the cart\n";
    cout << "2. Go back to dashboard\n";
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == 1) {
        addToCart();
    }
}

void addToCart() {
    if (cartCount >= MAX_PRODUCTS) {
        cout << "Cart is full! Cannot add more products.\n";
        return;
    }

    char productName[50];
    cout << "Enter the name of the product to add to the cart: ";
    cin.ignore();  // Clear the input buffer
    cin.getline(productName, 50);

    // No need to check for product name length since getline already limits it
    strcpy(cart[cartCount], productName);
    cartCount++;
    cout << "Product added to cart!\n";
}

void viewCart()
{
    if (cartCount == 0) {
        cout << "Your cart is empty.\n";
        return;
    }

    cout << "\n--- Your Cart ---\n";
    for (int i = 0; i < cartCount; i++) {
        cout << i + 1 << ". " << cart[i] << "\n";
    }
}

void checkout() {
    if (cartCount == 0) {
        cout << "Your cart is empty. Add some products first.\n";
        return;
    }

    cout << "\n--- Checkout ---\n";
    cout << "The following items will be purchased:\n";
    for (int i = 0; i < cartCount; i++) {
        cout << i + 1 << ". " << cart[i] << "\n";
    }

    ofstream file("orders.txt", ios::app);
    if (file.is_open()) {
        for (int i = 0; i < cartCount; i++) {
            file << cart[i] << "\n";
        }
        file.close();
        cout << "Order placed successfully!\n";
        cartCount = 0; // Empty the cart after checkout
    } else {
        cout << "Error processing the order.\n";
    }
}

void viewOrderHistory() {
    ifstream file("orders.txt");
    if (!file.is_open()) {
        cout << "Error opening orders file.\n";
        return;
    }

    char productName[50];
    cout << "\n--- Order History ---\n";
    while (file >> productName) {
        cout << "Product: " << productName << "\n";
    }
    file.close();
}

void submitSupportRequest() {
    char supportMessage[200];
    cout << "Enter your support request: ";
    cin.ignore();
    cin.getline(supportMessage, 200);

    ofstream file("support.txt", ios::app);
    if (file.is_open()) {
        file << supportMessage << "\n";
        file.close();
        cout << "Support request submitted successfully.\n";
    } else {
        cout << "Error submitting support request.\n";
    }
}