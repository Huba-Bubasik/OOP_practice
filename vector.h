#pragma once
#include <stdexcept>

template <typename T>
class Vector {
private:
    T* array;
    int size;
    int capacity;

public:
    Vector() : array(new T[10]), size(0), capacity(10) {}

    Vector(const Vector<T>& other)
        : array(new T[other.capacity]), size(other.size), capacity(other.capacity) {
        for (int i = 0; i < size; ++i) {
            array[i] = other.array[i];
        }
    }

    Vector<T>& operator=(const Vector<T>& other) {
        if (this != &other) {
            delete[] array;
            array = new T[other.capacity];
            size = other.size;
            capacity = other.capacity;
            for (int i = 0; i < size; ++i) {
                array[i] = other.array[i];
            }
        }
        return *this;
    }

    ~Vector() {
        delete[] array;
    }

    int getSize() const {
        return size;
    }

    int getCapasity() const {
        return capacity;
    }

    void push_back(T element) {
        if (size >= capacity) {
            int newCapacity = capacity * 2;
            T* newArray = new T[newCapacity];
            for (int i = 0; i < size; ++i) {
                newArray[i] = array[i];
            }
            delete[] array;
            array = newArray;
            capacity = newCapacity;
        }
        array[size++] = element;
    }

    void pop_back() {
        if (size > 0) {
            --size;
        }
    }

    T at(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return array[index];
    }

    T& operator[](int index) {
        return array[index];
    }

    const T& operator[](int index) const {
        return array[index];
    }
};