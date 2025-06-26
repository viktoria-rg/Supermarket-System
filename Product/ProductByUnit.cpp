#include "ProductByUnit.h"
#include <iostream>

using std::cout;
using std::endl;

ProductByUnit::ProductByUnit(const MyString& name, const Category& category, double price, int quantity)
    : Product(name, category, price), quantity(quantity) {}

void ProductByUnit::printInfo() const {
    cout << "Product (by unit): " << name
              << ", Category: " << category.getName()
              << ", Price per unit: " << price
              << ", Available: " << quantity << endl;
}

int ProductByUnit::getQuantity() const { 
    return quantity; 
}

void ProductByUnit::addAmount(double amount) { 
    quantity += (int)amount; 
}

bool ProductByUnit::removeAmount(double amount) {
    if (amount - quantity > 0.0001) {
        return false;
    }
    
    quantity -= (int)amount;
    return true;
} 

double ProductByUnit::getAvailable() const { 
    return quantity; 
}

