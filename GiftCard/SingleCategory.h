#pragma once
#include "GiftCard.h"
#include "../Product/Category.h"
#include "../Product/Product.h"

class SingleCategory : public GiftCard {
    Category category;

public:
    SingleCategory(const MyString& code, const Category& cat, int discountPercent);

    MyString getName() const override;
    bool isApplicable(const MyString& category) const override;
    MyString printCategories() const override;
    void print() const override;

};
