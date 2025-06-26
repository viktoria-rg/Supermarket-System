#include "AllProducts.h"

AllProducts::AllProducts(const MyString& code, int discountPercent)
    : GiftCard(code, discountPercent) {
}

MyString AllProducts::getName() const {
    return "AllProductsGiftCard";
}

bool AllProducts::isApplicable(const MyString& category) const {
    return true;
}

MyString AllProducts::printCategories() const {
    return "All";
}

void AllProducts::print() const {
    std::cout << "GiftCard [All] - Code: " << getCode()
              << ", Discount: " << getDiscount() << "%" << std::endl;
}


