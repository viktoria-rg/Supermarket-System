#pragma once
#include "GiftCard.h"
#include "../Product/Product.h"

class AllProducts: public GiftCard {
public:
    AllProducts(const MyString& code, int discountPercent);

    MyString getName() const override;
bool isApplicable(const MyString& category) const override;
MyString printCategories() const override;
void print() const override;

};
