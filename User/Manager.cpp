#include "Manager.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>

using std::cout;
using std::endl;

Manager::Manager(int id,
                const MyString& firstName,
                 const MyString& lastName,
                 const MyString& phone,
                 int age,
                 const MyString& hashedPassword)
    : User(id, firstName, lastName, phone, age, hashedPassword) {
        
    std::cout << "Manager constructor: start" << std::endl;
    specialCode = generateSpecialCode();
    std::cout << "Manager constructor: after generateSpecialCode" << std::endl;
    saveSpecialCodeToFile();
    std::cout << "Manager constructor: after saveSpecialCodeToFile" << std::endl;
}
    

MyString Manager::generateSpecialCode() {
    // format: digit, uppercase letter, uppercase letter, digit, digit, digit, lowercase letter
    char code[8]; 

    code[0] = '0' + (rand() % 10);
    code[1] = 'A' + (rand() % 26);
    code[2] = 'A' + (rand() % 26);
    code[3] = '0' + (rand() % 10);
    code[4] = '0' + (rand() % 10);
    code[5] = '0' + (rand() % 10);
    code[6] = 'a' + (rand() % 26);
    code[7] = '\0';
    
    return MyString(code);
}


void Manager::saveSpecialCodeToFile() const {
    //std::cout << "saveSpecialCodeToFile: start" << std::endl;
    MyString filename = MyString(id) + "_special_code.txt";
    //std::cout << "saveSpecialCodeToFile: filename = " << filename << std::endl;
    std::ofstream file(filename.c_str());
    //std::cout << "saveSpecialCodeToFile: after ofstream" << std::endl;
    if (file.is_open()) {
        file << specialCode;
        file.close();
        //std::cout << "saveSpecialCodeToFile: file written" << std::endl;
    } else {
        //std::cout << "saveSpecialCodeToFile: file could not be opened" << std::endl;
        throw std::runtime_error("Could not save special code to file!");
    }
}

UserRole Manager::getRole() const {
    return UserRole::Manager;
}


// TODO : should probavly not print special code, for debugging purposes only.
void Manager::printInfo() const {
    cout << "[Manager #" << id << "] "
              << firstName << " " << lastName
              << ", Age: " << age
              << ", Phone: " << phone
              << ", Code: " << specialCode
              << endl;
}

MyString Manager::getSpecialCode() const {
    return specialCode;
}
