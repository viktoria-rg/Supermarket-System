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

void ProductByUnit::addQuantity(int amount) { 
    quantity += amount; 
}

bool ProductByUnit::removeQuantity(int amount) {
    if (amount > quantity) {
        return false;
    }
    
    quantity -= amount;
    return true;
} 