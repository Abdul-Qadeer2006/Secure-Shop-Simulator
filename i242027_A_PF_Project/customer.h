// customer.h
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

const int MAX_PRODUCTS = 100;

// Function prototypes
void registerCustomer();
bool loginCustomer();
void customerDashboard();
void browseProducts();
void viewCart();
void checkout();
void addToCart();
void viewOrderHistory();
void submitSupportRequest();
void whishlist();

#endif // CUSTOMER_H