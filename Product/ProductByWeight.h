#pragma once
#include "Product.h"

class ProductByWeight : public Product {
    double kilograms;
public:
    ProductByWeight(const MyString& name, const Category& category, double price, double kilograms);
    
    void printInfo() const override;
    
    //getter
    double getKilograms() const;
    
    //modifiers
    void addKilograms(double amount);
    bool removeKilograms(double amount);

}; 