#pragma once
#include "../Utils/MyString.h"

enum class UserRole
{
    None,
    Cashier,
    Manager
};

// TODO hashing password

class User {
protected:
    int id;
    MyString firstName;
    MyString lastName;
    MyString phone;
    int age;
    MyString hashedPassword;

public:
    User(int id,
        const MyString& firstName,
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
    const MyString& getPassword() const;
    bool checkPassword(const MyString& attemptHash) const;

    void setId(int id);

    virtual UserRole getRole() const = 0;
    virtual void printInfo() const = 0;

    virtual void incrementTransactionCount();
};
