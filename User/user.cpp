#include "User.h"
#include <iostream>

// Initialize the static member
int User::idCounter = 1;

User::User(const MyString& firstName,
           const MyString& lastName,
           const MyString& phone,
           int age,
           const MyString& hashedPassword)
    : id(idCounter++),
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

bool User::checkPassword(const MyString& attemptHash) const {
    return hashedPassword == attemptHash;
} 