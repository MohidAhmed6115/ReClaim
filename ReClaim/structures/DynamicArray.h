#pragma once

#include <stdexcept>

template <typename T>
class DynamicArray {
private:
    int size;
    int capacity;
    T* arr;

    void resize() {
        int newCapacity = capacity * 2;
        T* newArr = new T[newCapacity];

        for (int i = 0; i < size; i++) {
            newArr[i] = arr[i];
        }

        delete[] arr;

        arr = newArr;
        capacity = newCapacity;
    }

public:

    // Constructor
    DynamicArray() : size(0), capacity(5),
                     arr(new T[capacity]) {}

    // Destructor
    ~DynamicArray() {
        delete[] arr;
    }

    // Prevent unsafe shalslow copying
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    // Append an element
    void append(const T& data) {
        if (size == capacity)
            resize();

        arr[size] = data;
        size++;
    }

    T& operator[](int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Invalid array index");
        
        return arr[index];
    }

    // Read-only subscript operator
    const T& operator[](int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("Invalid array index");

        return arr[index];
    }

    int getSize() const {
        return size;
    }

    int getCapacity() const {
        return capacity;
    }
};