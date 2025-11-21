#include "string.h"
#include <cstring>
#include <cstdlib>

const size_t String::npos = static_cast<size_t>(-1);
String::String() : data(nullptr), length_val(0), capacity_val(0) {}//создает пустую стр

String::String(const char* str, size_t len) {//из чар строки
    if (str && len > 0) {
        length_val = len;
        capacity_val = length_val + 1;
        data = new char[capacity_val];
        memcpy(data, str, len);
        data[len] = '\0';
    } else {
        data = nullptr;
        length_val = 0;
        capacity_val = 0;
    }
}

String::String(const char* str) {//из чар с опр длины
    if (str) {
        length_val = strlen(str);
        capacity_val = length_val + 1;
        data = new char[capacity_val];
        strcpy(data, str);
    } else {
        data = nullptr;
        length_val = 0;
        capacity_val = 0;
    }
}

String::String(const String& other) {//полное копирование
    length_val = other.length_val;
    capacity_val = other.capacity_val;
    if (other.data) {
        data = new char[capacity_val];
        strcpy(data, other.data);
    } else {
        data = nullptr;
    }
}
//перемещение
String::String(String&& other) noexcept
    : data(other.data), length_val(other.length_val), capacity_val(other.capacity_val) {
    other.data = nullptr;
    other.length_val = 0;
    other.capacity_val = 0;
}

String::~String() {
    delete[] data;
}

void String::resize(size_t new_capacity) {//новая память
    if (new_capacity <= capacity_val) return;
    
    char* new_data = new char[new_capacity];
    if (data) {
        strcpy(new_data, data);
    }
    delete[] data;
    data = new_data;
    capacity_val = new_capacity;
}

String& String::operator=(const String& other) {//присваивание
    if (this != &other) {
        delete[] data;
        length_val = other.length_val;
        capacity_val = other.capacity_val;
        if (other.data) {
            data = new char[capacity_val];
            strcpy(data, other.data);
        } else {
            data = nullptr;
        }
    }
    return *this;
}

String& String::operator=(String&& other) noexcept {//присваивание
    if (this != &other) {
        delete[] data;
        data = other.data;
        length_val = other.length_val;
        capacity_val = other.capacity_val;
        other.data = nullptr;
        other.length_val = 0;
        other.capacity_val = 0;
    }
    return *this;
}

String& String::operator=(const char* str) {//присваивание
    delete[] data;
    if (str) {
        length_val = strlen(str);
        capacity_val = length_val + 1;
        data = new char[capacity_val];
        strcpy(data, str);
    } else {
        data = nullptr;
        length_val = 0;
        capacity_val = 0;
    }
    return *this;
}

bool String::operator==(const String& other) const {//сравнение
    if (length_val != other.length_val) return false;
    if (data == nullptr && other.data == nullptr) return true;
    if (data == nullptr || other.data == nullptr) return false;
    return strcmp(data, other.data) == 0;
}

bool String::operator==(const char* str) const {//сравнение
    if (data == nullptr && str == nullptr) return true;
    if (data == nullptr || str == nullptr) return false;
    return strcmp(data, str) == 0;
}

bool String::operator!=(const String& other) const {//сравнение
    return !(*this == other);
}

bool String::operator!=(const char* str) const {//сравнение
    return !(*this == str);
}

bool String::operator<(const String& other) const {//сравнение
    if (data == nullptr && other.data == nullptr) return false;
    if (data == nullptr) return true;
    if (other.data == nullptr) return false;
    return strcmp(data, other.data) < 0;
}

bool String::operator>(const String& other) const {//сравнение
    if (data == nullptr && other.data == nullptr) return false;
    if (data == nullptr) return false;
    if (other.data == nullptr) return true;
    return strcmp(data, other.data) > 0;
}

String String::operator+(const String& other) const {//сложение строк
    String result;
    result.length_val = length_val + other.length_val;
    result.capacity_val = result.length_val + 1;
    result.data = new char[result.capacity_val];
    
    if (data) {
        strcpy(result.data, data);
    }
    if (other.data) {
        strcpy(result.data + length_val, other.data);
    }
    
    return result;
}

String String::operator+(const char* str) const {//прибавление чара
    String result = *this; 
    result += str; 
    return result; 
} 

String& String::operator+=(const String& other) {
    if (other.empty()) return *this;
    
    size_t new_length = length_val + other.length_val;
    if (new_length + 1 > capacity_val) {
        resize(new_length + 1);
    }
    
    if (other.data) {
        strcpy(data + length_val, other.data);
    }
    length_val = new_length;
    
    return *this;
}

String& String::operator+=(const char* str) {
    if (!str) return *this;
    
    size_t str_len = strlen(str);
    size_t new_length = length_val + str_len;
    if (new_length + 1 > capacity_val) {
        resize(new_length + 1);
    }
    
    strcpy(data + length_val, str);
    length_val = new_length;
    
    return *this;
}

String& String::operator+=(char c) {
    push_back(c);
    return *this;
}

char& String::operator[](size_t index) {
    return data[index];
}

const char& String::operator[](size_t index) const {
    return data[index];
}

const char* String::c_str() const {
    return data ? data : "";
}

size_t String::length() const {
    return length_val;
}

size_t String::size() const {
    return length_val;
}

bool String::empty() const {
    return length_val == 0;
}

void String::clear() {
    delete[] data;
    data = nullptr;
    length_val = 0;
    capacity_val = 0;
}

void String::push_back(char c) {
    if (length_val + 1 >= capacity_val) {
        resize(capacity_val == 0 ? 8 : capacity_val * 2);
    }
    data[length_val] = c;
    data[length_val + 1] = '\0';
    length_val++;
}

size_t String::find(char c) const {
    if (!data) return npos;
    for (size_t i = 0; i < length_val; i++) {
        if (data[i] == c) return i;
    }
    return npos;
}

String String::substr(size_t pos, size_t len) const {
    if (pos >= length_val) return String();
    
    size_t actual_len = len;
    if (pos + len > length_val) {
        actual_len = length_val - pos;
    }
    
    String result;
    result.resize(actual_len + 1);
    for (size_t i = 0; i < actual_len; i++) {
        result.data[i] = data[pos + i];
    }
    result.data[actual_len] = '\0';
    result.length_val = actual_len;
    
    return result;
}

String String::from_int(int value) {
    char buffer[32];
    int i = 0;
    bool negative = value < 0;
    
    if (negative) value = -value;
    
    do {
        buffer[i++] = '0' + (value % 10);
        value /= 10;
    } while (value > 0);
    
    if (negative) buffer[i++] = '-';
    
    String result;
    result.resize(i + 1);
    for (int j = 0; j < i; j++) {
        result.data[j] = buffer[i - j - 1];
    }
    result.data[i] = '\0';
    result.length_val = i;
    
    return result;
}

String String::from_double(double value) {
    int int_part = static_cast<int>(value);
    double fractional = value - int_part;
    
    String result = from_int(int_part);
    result += ".";
    
    for (int i = 0; i < 6; i++) {
        fractional *= 10;
        int digit = static_cast<int>(fractional);
        result += from_int(digit);
        fractional -= digit;
    }
    
    return result;
}

int String::to_int() const {
    if (!data) return 0;
    return atoi(data);
}

double String::to_double() const {
    if (!data) return 0.0;
    return atof(data);
}

bool operator==(const char* lhs, const String& rhs) {
    return rhs == lhs;
}

bool operator!=(const char* lhs, const String& rhs) {
    return rhs != lhs;
}

String operator+(const char* lhs, const String& rhs) { 
    String result(lhs); 
    result += rhs; 
    return result; 
}
