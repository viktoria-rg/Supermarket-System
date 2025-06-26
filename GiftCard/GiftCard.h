#pragma once
#include "../Utils/MyString.h"

class GiftCard {
protected:
    MyString code;
    double discount;
    static int counter;
    bool used = false;


    //MyString generateCode();

public:
    GiftCard(const MyString& code, int discountPercent);

    virtual ~GiftCard() = default;

    const MyString& getCode() const { return code; }
    double getDiscount() const { return discount; }

    virtual MyString getName() const = 0;
    virtual bool isApplicable(const MyString& category) const;
    virtual MyString printCategories() const = 0;
    virtual void print() const = 0;
    bool isUsed() const;
    void markUsed();

    
};
