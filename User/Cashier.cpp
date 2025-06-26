#include "Cashier.h"
#include <iostream>

using std::cout;
using std::endl;

Cashier::Cashier(int id,
                 const MyString& firstName,
                 const MyString& lastName,
                 const MyString& phone,
                 int age,
                 const MyString& hashedPassword)
    : User(id, firstName, lastName, phone, age, hashedPassword),
      transactionCount(0) {}

UserRole Cashier::getRole() const {
    return UserRole::Cashier;
}

void Cashier::printInfo() const {
    std::cout << "[Cashier #" << id << "] "
              << firstName << " " << lastName
              << ", Age: " << age
              << ", Phone: " << phone
              << ", Transactions: " << transactionCount
              << std::endl;
    printWarnings();
}

int Cashier::getTransactionCount() const {
    return transactionCount;
}

void Cashier::incrementTransactionCount() {
    ++transactionCount;

    if (transactionCount % 3 == 0 && warnings.size() > 0) {
        warnings.removeAt(0);
        cout << "Oldest warning has been cleared due to 3 completed transactions." << endl;
    }
}

void Cashier::addWarning(const Warning& warning) {
    warnings.push_back(warning);
}

void Cashier::printWarnings() const {
    if (warnings.size() == 0) {
        cout << "No warnings.\n";
        return;
    }

    cout << "Warnings (" << warnings.size() << "):\n";
    
    for (int i = 0; i < warnings.size(); ++i) {
        const Warning& w = warnings[i];
        cout << "  From: " << w.sender
                  << ", Description: " << w.description
                  << ", Criticality: ";
        switch (w.criticality) {
            case Criticality::Low: std::cout << "Low (100)"; break;
            case Criticality::Medium: std::cout << "Medium (200)"; break;
            case Criticality::High: std::cout << "High (300)"; break;
        }
        cout << endl;
    }
}


int Cashier::getTotalWarningPoints() const {
    int total = 0;
    for (int i = 0; i < warnings.size(); ++i) {
        total += static_cast<int>(warnings[i].criticality);
    }
    return total;
}
