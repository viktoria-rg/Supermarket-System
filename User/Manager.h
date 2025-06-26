#pragma once
#include "User.h"

class Manager : public User {
private:
    MyString specialCode;
    
    MyString generateSpecialCode();
    void saveSpecialCodeToFile() const;

public:
    Manager(int id,
        const MyString& firstName,
            const MyString& lastName,
            const MyString& phone,
            int age,
            const MyString& hashedPassword);

    UserRole getRole() const override;
    void printInfo() const override;

    MyString getSpecialCode() const;
};
