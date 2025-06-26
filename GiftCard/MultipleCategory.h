#pragma once
#include "GiftCard.h"
#include "../Product/Category.h"
#include "../Product/Product.h"
#include "../Utils/MyVector.hpp"

class MultipleCategory : public GiftCard {
    MyVector<Category> categories;

public:
    MultipleCategory(const MyString& code, const MyVector<Category>& cats, int discountPercent);
    
    ~MultipleCategory() = default;

    MyString getName() const override;
    bool isApplicable(const MyString& category) const override;
    MyString printCategories() const override;
    void print() const override;

};
