#pragma once

#include <stdexcept>

template <typename T>
class DynamicArray {
private:
    int size;
    int capacity;
    T* arr;

    void resize();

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
    void append(const T& data);

    T& operator[](int index);

    // Read-only subscript operator
    const T& operator[](int index) const;

    int getSize() const;

    int getCapacity() const;
};

#include "DynamicArray.c++"
