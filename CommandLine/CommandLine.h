#pragma once
#include "../System/System.h"
#include "../Utils/MyString.h"
#include <iostream>


class CommandLine {
private:
    System* system; // pointer to the main system

public:
    CommandLine(System* sys) : system(sys) {}
    void run();
    void handleCommand(const MyVector<MyString>& tokens);
};
