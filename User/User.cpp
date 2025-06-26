#include "User.h"
#include <iostream>



User::User(int id,
    const MyString& firstName,
           const MyString& lastName,
           const MyString& phone,
           int age,
           const MyString& hashedPassword)
    : id(id),
      firstName(firstName),
      lastName(lastName),
      phone(phone),
      age(age),
      hashedPassword(hashedPassword) {}

int User::getId() const {
    return id;
}

const MyString& User::getFirstName() const {
    return firstName;
}

const MyString& User::getLastName() const {
    return lastName;
}

MyString User::getFullName() const {
    return firstName + " " + lastName;
}

const MyString& User::getPhone() const {
    return phone;
}

int User::getAge() const {
    return age;
}

const MyString& User::getPassword() const {
    return hashedPassword;
}

bool User::checkPassword(const MyString& attemptHash) const {
    return hashedPassword == attemptHash;
} 

void User::incrementTransactionCount() {}

void User::setId(int newId) {
    id = newId;
}