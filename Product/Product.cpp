#include "Product.h"

Product::Product(const MyString& name, const Category& category, double price)
    : name(name), category(category), price(price) {}

const MyString& Product::getName() const { return name; }
const Category& Product::getCategory() const { return category; }
double Product::getPrice() const { return price; } 