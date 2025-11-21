#ifndef STRING_H
#define STRING_H

#include <iostream>

class String {
private:
    char* data;
    size_t length_val;
    size_t capacity_val;

    void resize(size_t new_capacity);

public:
    static const size_t npos;
    //конструкторы создания строк
    String();
    String(const char* str);
    String(const String& other);
    String(String&& other) noexcept;
    String(const char* str, size_t len);
    ~String();
    
    //присваивание
    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;
    String& operator=(const char* str);
    
    //сравнение
    bool operator==(const String& other) const;
    bool operator==(const char* str) const;
    bool operator!=(const String& other) const;
    bool operator!=(const char* str) const;
    bool operator<(const String& other) const;
    bool operator>(const String& other) const;
    
    //изменение строки
    String operator+(const String& other) const;
    String operator+(const char* str) const;
    String& operator+=(const String& other);
    String& operator+=(const char* str);
    String& operator+=(char c);
    
    //доступ
    char& operator[](size_t index);
    const char& operator[](size_t index) const;
    
    //доп инфа
    const char* c_str() const;
    size_t length() const;
    size_t size() const;
    bool empty() const;
    
    void clear();
    void push_back(char c);
    
    //роиск
    size_t find(char c) const;
    String substr(size_t pos, size_t len) const;
    
    //преобразование
    static String from_int(int value);
    static String from_double(double value);
    int to_int() const;
    double to_double() const;
};


bool operator==(const char* lhs, const String& rhs);
bool operator!=(const char* lhs, const String& rhs);
String operator+(const char* lhs, const String& rhs);
#endif
