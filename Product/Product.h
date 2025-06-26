#pragma once
#include "../Utils/MyString.h"
#include "Category.h"

class Product {
protected:
    MyString name;
    Category category;
    double price;
public:
    Product(const MyString& name, const Category& category, double price);
    virtual ~Product() = default;

    virtual void printInfo() const = 0;
    
    // getters
    const MyString& getName() const;
    const Category& getCategory() const;
    double getPrice() const;

    virtual double getAvailable() const = 0;
    virtual bool removeAmount(double quantity) = 0;
    virtual void addAmount(double quantity) = 0;

}; 