#pragma once
#include "../Utils/MyString.h"

enum class UserRole
{
    None,
    Cashier,
    Manager
};

class User {
protected:
    static int idCounter;
    int id;
    MyString firstName;
    MyString lastName;
    MyString phone;
    int age;
    MyString hashedPassword;

public:
    User(const MyString& firstName,
         const MyString& lastName,
         const MyString& phone,
         int age,
         const MyString& hashedPassword);

    virtual ~User() = default;

    int getId() const;
    const MyString& getFirstName() const;
    const MyString& getLastName() const;
    MyString getFullName() const;
    const MyString& getPhone() const;
    int getAge() const;
    bool checkPassword(const MyString& attemptHash) const;

    virtual UserRole getRole() const = 0;
    virtual void printInfo() const = 0;
};
