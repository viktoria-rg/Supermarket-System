#include "SingleCategory.h"

SingleCategory::SingleCategory(const MyString& code, const Category& cat, int discountPercent)
    : GiftCard(code, discountPercent), category(cat) {
}

MyString SingleCategory::getName() const {
    return "SingleCategoryGiftCard";
}

bool SingleCategory::isApplicable(const MyString& categoryName) const {
    return category.getName() == categoryName;
}

MyString SingleCategory::printCategories() const {
    return category.getName();
}

void SingleCategory::print() const {
    std::cout << "GiftCard [Single] - Code: " << getCode()
              << ", Category: " << category.getName()
              << ", Discount: " << getDiscount() << "%" << std::endl;
}

