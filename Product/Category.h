#pragma once
#include "../Utils/MyString.h"

class Category {
    MyString name;
    MyString description;

public:
    Category();
    Category(const MyString& name, const MyString& description);
    const MyString& getName() const;
    const MyString& getDescription() const;
}; 