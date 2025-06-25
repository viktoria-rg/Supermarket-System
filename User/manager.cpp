#include "Manager.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>

using std::cout;
using std::endl;

Manager::Manager(const MyString& firstName,
                 const MyString& lastName,
                 const MyString& phone,
                 int age,
                 const MyString& hashedPassword)
    : User(firstName, lastName, phone, age, hashedPassword) {
        
        // TODO: remove after debugging
        /*
        specialCode = generateSpecialCode();
        saveSpecialCodeToFile();
        */

      {
    std::cout << "Manager constructor: start" << std::endl;
    specialCode = generateSpecialCode();
    std::cout << "Manager constructor: after generateSpecialCode" << std::endl;
    saveSpecialCodeToFile();
    std::cout << "Manager constructor: after saveSpecialCodeToFile" << std::endl;
}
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

/*TODO: remove after debugging
void Manager::saveSpecialCodeToFile() const {


    // Create filename: <manager_id>_special_code.txt
    MyString filename = MyString(id) + "_special_code.txt";
    
    std::ofstream file(filename.c_str());
    if (file.is_open()) {
        file << specialCode;
        file.close();
        std::cout << "Special code saved to: " << filename << std::endl;
    } 
    
    else {
        throw std::runtime_error("Could not save special code to file: " + std::string(filename.c_str()));
    }
}
*/

void Manager::saveSpecialCodeToFile() const {
    std::cout << "saveSpecialCodeToFile: start" << std::endl;
    MyString filename = MyString(id) + "_special_code.txt";
    std::cout << "saveSpecialCodeToFile: filename = " << filename << std::endl;
    std::ofstream file(filename.c_str());
    std::cout << "saveSpecialCodeToFile: after ofstream" << std::endl;
    if (file.is_open()) {
        file << specialCode;
        file.close();
        std::cout << "saveSpecialCodeToFile: file written" << std::endl;
    } else {
        std::cout << "saveSpecialCodeToFile: file could not be opened" << std::endl;
        throw std::runtime_error("Could not save special code to file!");
    }
}

UserRole Manager::getRole() const {
    return UserRole::Manager;
}


// TODO : should not print special code, for debugging purposes only.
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
