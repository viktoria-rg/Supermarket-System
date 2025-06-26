#include "HelperFunctions.h"

MyString roleToString(UserRole role) {
    switch (role) {
        case UserRole::Manager: return "Manager";
        case UserRole::Cashier: return "Cashier";
        case UserRole::None: return "None";
        default: return "Unknown";
    }
}