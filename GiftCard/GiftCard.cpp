#include "GiftCard.h"

int GiftCard::counter = 0;


GiftCard::GiftCard(const MyString& code, int discountPercent)
    : code(code), discount(discountPercent) {}

bool GiftCard::isApplicable(const MyString& category) const {
    return false; // default implementation - should be overridden by derived classes
}

bool GiftCard::isUsed() const { 
    return used; 
}

void GiftCard::markUsed() { 
    used = true;
}

