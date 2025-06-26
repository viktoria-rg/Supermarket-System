#include "MyString.h"
#include <cstring>
#include <algorithm>
#pragma warning (disable : 4996)


static unsigned roundToPowerOfTwo(unsigned v) //static! -> will be discused in the next lecture
{
    v--;
    v |= v >> 1;
    v |= v >> 2;
    v |= v >> 4;
    v |= v >> 8;
    v |= v >> 16;
    v++;
    return v;
}

static unsigned dataToAllocByStringLen(unsigned stringLength)
{
    return std::max(roundToPowerOfTwo(stringLength + 1), 16u);
}

MyString::MyString() : MyString("") {}

MyString::MyString(const char* data) 
{
    _size = std::strlen(data);
    _allocatedDataSize = dataToAllocByStringLen(_size);
    _data = new char[_allocatedDataSize];
    std::strcpy(_data, data);
}

MyString::MyString(size_t stringLength) 
{
    _allocatedDataSize = dataToAllocByStringLen(stringLength);
    _data = new char[_allocatedDataSize];
    _size = 0;
    _data[0] = '\0';
}

MyString::MyString(const MyString& other) 
{
    copyFrom(other);
}

MyString& MyString::operator=(const MyString& other) 
{
    if (this != &other) {
        free();
        copyFrom(other);
    }
    return *this;
}

MyString::~MyString() 
{
    free();
}

size_t MyString::getCapacity() const 
{
    return _allocatedDataSize - 1;
}

size_t MyString::getSize() const 
{
    return _size;
}

const char* MyString::c_str() const 
{
    return _data;
}

MyString& MyString::operator+=(const MyString& other) 
{
    if (getSize() + other.getSize() + 1 > _allocatedDataSize)
        resize(dataToAllocByStringLen(getSize() + other.getSize()));

    // we need to use strncat instead of strcat, because strcat will not work for str += str 
    // (the terminating zero of str will be destroyed by the first char)
    std::strncat(_data, other._data, other.getSize()); 
    
    _size = getSize() + other.getSize();
    return *this;
}

char& MyString::operator[](size_t index) 
{
    return _data[index]; // no security check!!
}

const char& MyString::operator[](size_t index) const 
{
    return _data[index]; // no security check!!
}

std::ostream& operator<<(std::ostream& os, const MyString& str) {
    os << str.c_str();
    return os;
}

std::istream& operator>>(std::istream& is, MyString& ref)
{
    char buff[1024];
    is >> buff;
    size_t buffStringSize = std::strlen(buff);

    if (buffStringSize > ref.getCapacity())
        ref.resize(dataToAllocByStringLen(buffStringSize));

    strcpy(ref._data, buff);
    ref._size = buffStringSize;
    return is;
}

void MyString::resize(unsigned newAllocatedDataSize)
{
    char* newData = new char[newAllocatedDataSize + 1];
    std::strcpy(newData, _data);
    delete[] _data;
    _data = newData;
    _allocatedDataSize = newAllocatedDataSize;
}

void MyString::free() 
{
    delete[] _data;
}

void MyString::copyFrom(const MyString& other) 
{
    _allocatedDataSize = other._allocatedDataSize;
    _data = new char[_allocatedDataSize];
    std::strcpy(_data, other._data);
    _size = other._size;
}

MyString operator+(const MyString& lhs, const MyString& rhs) 
{
    MyString result(lhs.getSize() + rhs.getSize());
    result += lhs; // no resize is needed
    result += rhs;
    return result;
}

bool operator==(const MyString& lhs, const MyString& rhs) 
{
    return std::strcmp(lhs.c_str(), rhs.c_str()) == 0;
}

bool operator==(const MyString& lhs, const char* rhs){
    return std::strcmp(lhs.c_str(), rhs) == 0;
}
bool operator==(const char* lhs, const MyString& rhs) {
    return std::strcmp(lhs, rhs.c_str()) == 0;
}


bool operator!=(const MyString& lhs, const MyString& rhs) 
{
    return std::strcmp(lhs.c_str(), rhs.c_str()) != 0;
}

bool operator<(const MyString& lhs, const MyString& rhs) 
{
    return std::strcmp(lhs.c_str(), rhs.c_str()) < 0;
}

bool operator<=(const MyString& lhs, const MyString& rhs) 
{
    return std::strcmp(lhs.c_str(), rhs.c_str()) <= 0;
}

bool operator>(const MyString& lhs, const MyString& rhs) 
{
    return std::strcmp(lhs.c_str(), rhs.c_str()) > 0;
}

bool operator>=(const MyString& lhs, const MyString& rhs) 
{
    return std::strcmp(lhs.c_str(), rhs.c_str()) >= 0;
}

// helper function for the conversion of an int to a char*
void MyString::intToCStr(int value, char* buffer) {
    int i = 0;
    bool isNegative = false;

    // if the value is 0, return 0
    if (value == 0) {
        buffer[i++] = '0';
        buffer[i] = '\0';
        return;
    }

    // check for negative
    if (value < 0) {
        isNegative = true;
        value = -value;
    }
    
    // convert the value to a string
    char temp[20];
    int j = 0;
    
    while (value > 0) {
        temp[j++] = (value % 10) + '0';
        value /= 10;
    }

    // add the negative sign if the value is negative
    if (isNegative) {
        temp[j++] = '-';
    }
    
    // reverse temp into buffer
    for (int k = 0; k < j; ++k) {
        buffer[k] = temp[j - k - 1];
    }
    buffer[j] = '\0';
}

// converting constructor - from int to MyString
MyString::MyString(int value) {
    char buffer[20];
    intToCStr(value, buffer);
    
    _size = strlen(buffer);
    _allocatedDataSize = _size + 1;
    _data = new char[_allocatedDataSize];
    strcpy(_data, buffer);
}

int MyString::toInt() const {
    int result = 0;
    int sign = 1;
    int i = 0;

    // skip empty symbols (if there are)
    while (_data[i] == ' ' || _data[i] == '\t') {
        ++i;
    }

    // check for sign
    if (_data[i] == '-') {
        sign = -1;
        ++i;
    } else if (_data[i] == '+') {
        ++i;
    }

    // go through each character and convert it to a digit
    while (_data[i] >= '0' && _data[i] <= '9') {
        result = result * 10 + (_data[i] - '0');
        ++i;
    }

    return result * sign;
}


MyString::MyString(double value) {
    char buffer[32]; 
    int intPart = (int)value;
    intToCStr(intPart, buffer);

    // add the decimal part
    int len = strlen(buffer);
    buffer[len] = '.';

    // add the decimal part - 2 digits after the decimal point
    double fraction = value - intPart;
    for (int i = 1; i <= 2; ++i) { 
        fraction *= 10;
        int digit = (int)fraction;
        buffer[len + i] = '0' + digit;
        fraction -= digit;
    }
    buffer[len + 3] = '\0';

    // set the size and allocated data size
    _size = strlen(buffer);
    _allocatedDataSize = _size + 1;
    _data = new char[_allocatedDataSize];
    strcpy(_data, buffer);
}


MyVector<MyString> MyString::split(char delimiter) const {
    MyVector<MyString> result;
    const char* str = c_str();
    MyString current;

    for (int i = 0; str[i] != '\0'; ++i) {
        if (str[i] == delimiter) {
            if (current.getSize() > 0) result.push_back(current);
            current = MyString();
        } else {
            current += str[i];
        }
    }
    if (current.getSize() > 0) result.push_back(current);
    return result;
}


MyString& MyString::operator+=(char c) {
    if (_size + 2 > _allocatedDataSize) {
        resize(dataToAllocByStringLen(_size + 1));
    }

    _data[_size] = c;
    _size++;
    _data[_size] = '\0';

    return *this;
}

std::istream& getline(std::istream& in, MyString& str) {
    char buffer[1024];
    in.getline(buffer, 1024);  
    str = MyString(buffer);   
    return in;
}


double MyString::toDouble() const {
    double result = 0.0;
    double fraction = 0.0;
    int sign = 1;
    bool afterDecimal = false;
    double divisor = 10.0;

    int i = 0;
    while (_data[i] == ' ' || _data[i] == '\t') ++i;

    if (_data[i] == '-') { sign = -1; ++i; }
    else if (_data[i] == '+') { ++i; }

    for (; _data[i] != '\0'; ++i) {
        if (_data[i] == '.') {
            afterDecimal = true;
            continue;
        }

        if (_data[i] < '0' || _data[i] > '9') break;

        int digit = _data[i] - '0';

        if (!afterDecimal) {
            result = result * 10 + digit;
        } else {
            fraction += digit / divisor;
            divisor *= 10;
        }
    }

    return sign * (result + fraction);
}
