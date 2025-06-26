#include "Category.h"

Category::Category() : name(), description() {}

Category::Category(const MyString& name, const MyString& description)
    : name(name), description(description) {}

const MyString& Category::getName() const {
    return name; 
    }

const MyString& Category::getDescription() const {
    return description; 
} 