#pragma once
#include "../Utils/MyString.h"

enum class Criticality {
    Low = 100,
    Medium = 200,
    High = 300
};

struct Warning {
    MyString sender;
    MyString description;
    Criticality criticality;

    Warning() : sender(), description(), criticality(Criticality::Low) {} 

    Warning(const MyString& sender,
            const MyString& description,
            Criticality criticality)
        : sender(sender), description(description), criticality(criticality) {}
}; 