#include "ProductByWeight.h"
#include <iostream>

using std::cout;
using std::endl;

ProductByWeight::ProductByWeight(const MyString& name, const Category& category, double price, double kilograms)
    : Product(name, category, price), kilograms(kilograms) {}

void ProductByWeight::printInfo() const {
    cout << "Product (by weight): " << name
              << ", Category: " << category.getName()
              << ", Price per kg: " << price
              << ", Available: " << kilograms << " kg" << endl;
}

double ProductByWeight::getKilograms() const { 
    return kilograms; 
}

void ProductByWeight::addAmount(double amount) { 
    kilograms += amount; 
}

bool ProductByWeight::removeAmount(double amount) {
    if (amount > kilograms) {
        return false;
    }

    kilograms -= amount;
    return true;
} 

double ProductByWeight::getAvailable() const { 
    return kilograms; 
}

