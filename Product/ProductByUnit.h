#pragma once
#include "Product.h"

class ProductByUnit : public Product {
    int quantity;
public:
    ProductByUnit(const MyString& name, const Category& category, double price, int quantity);
    
    void printInfo() const override;
    
    //getter
    int getQuantity() const;
    
    // modifiers
    void addQuantity(int amount);
    bool removeQuantity(int amount);
}; 