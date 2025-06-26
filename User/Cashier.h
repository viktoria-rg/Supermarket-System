#pragma once
#include "User.h"
#include "../Utils/MyVector.hpp"
#include "../User/Warning.h"

class Cashier : public User {
private:
    int transactionCount;
    MyVector<Warning> warnings;

public:
    Cashier(int id,
            const MyString& firstName,
            const MyString& lastName,
            const MyString& phone,
            int age,
            const MyString& hashedPassword);

    
    UserRole getRole() const override;
    void printInfo() const override;

    int getTransactionCount() const;
    void incrementTransactionCount() override;

    void addWarning(const Warning& warning);
    void printWarnings() const;
    int getTotalWarningPoints() const;
};
