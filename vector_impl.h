#ifndef VECTOR_IMPL_H
#define VECTOR_IMPL_H

#include "vector.h"

//конст копирования
template<typename T>
Vector<T>::Vector(const Vector& other) 
    : capacity(other.capacity), size_val(other.size_val) {
    data = new T[capacity];
    for (size_t i = 0; i < size_val; i++) {
        data[i] = other.data[i];
    }
}

//опер присваивания
template<typename T>
Vector<T>& Vector<T>::operator=(const Vector& other) {
    if (this != &other) {
        delete[] data;
        capacity = other.capacity;
        size_val = other.size_val;
        data = new T[capacity];
        for (size_t i = 0; i < size_val; i++) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

//конст перемещения
template<typename T>
Vector<T>::Vector(Vector&& other) noexcept 
    : data(other.data), capacity(other.capacity), size_val(other.size_val) {
    other.data = nullptr;
    other.capacity = 0;
    other.size_val = 0;
}

//оператор перемещения
template<typename T>
Vector<T>& Vector<T>::operator=(Vector&& other) noexcept {
    if (this != &other) {
        delete[] data;
        data = other.data;
        capacity = other.capacity;
        size_val = other.size_val;
        other.data = nullptr;
        other.capacity = 0;
        other.size_val = 0;
    }
    return *this;
}

template<typename T>
Vector<T>::Vector() : data(nullptr), capacity(0), size_val(0) {}

template<typename T>
Vector<T>::~Vector() {
    delete[] data;
}

template<typename T>
void Vector<T>::push_back(const T& value) {
    if (size_val >= capacity) {
        size_t new_capacity = capacity == 0 ? 1 : capacity * 2;
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i < size_val; i++) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }
    data[size_val++] = value;
}

template<typename T>
T& Vector<T>::operator[](size_t index) {
    return data[index];
}

template<typename T>
const T& Vector<T>::operator[](size_t index) const {
    return data[index];
}

template<typename T>
size_t Vector<T>::size() const {
    return size_val;
}

template<typename T>
bool Vector<T>::empty() const {
    return size_val == 0;
}

template<typename T>
void Vector<T>::clear() {
    delete[] data;
    data = nullptr;
    capacity = 0;
    size_val = 0;
}

template<typename T>
Vector<T>::Iterator::Iterator(T* p) : ptr(p) {}

template<typename T>
T& Vector<T>::Iterator::operator*() { 
    return *ptr; 
}

template<typename T>
typename Vector<T>::Iterator& Vector<T>::Iterator::operator++() { 
    ptr++; 
    return *this; 
}

template<typename T>
bool Vector<T>::Iterator::operator!=(const Iterator& other) { 
    return ptr != other.ptr; 
}

template<typename T>
typename Vector<T>::Iterator Vector<T>::begin() { 
    return Iterator(data); 
}

template<typename T>
typename Vector<T>::Iterator Vector<T>::end() { 
    return Iterator(data + size_val); 
}

#endif
