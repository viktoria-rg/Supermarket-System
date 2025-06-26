#include "MultipleCategory.h"

    MultipleCategory::MultipleCategory(const MyString& code, const MyVector<Category>& cats, int discountPercent)
        : GiftCard(code, discountPercent), categories(cats) {
}

    MyString MultipleCategory::getName() const {
    return "MultipleCategoryGiftCard";
}

bool MultipleCategory::isApplicable(const MyString& categoryName) const {
    for (int i = 0; i < categories.size(); ++i) {
        if (categories[i].getName() == categoryName) {
            return true;
        }
    }
    return false;
}

MyString MultipleCategory::printCategories() const {
    MyString result = "";
    for (int i = 0; i < categories.size(); ++i) {
        if (i > 0) result = result + ", ";
        result = result + categories[i].getName();
    }
    return result;
}

void MultipleCategory::print() const {
    std::cout << "GiftCard [Multiple] - Code: " << getCode()
              << ", Categories: " << printCategories()
              << ", Discount: " << getDiscount() << "%" << std::endl;
}

