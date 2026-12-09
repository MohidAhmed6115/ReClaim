#include "./structures/DynamicArray.h"

template <typename T>
void DynamicArray<T>::resize()
{
    int newCapacity = capacity * 2;
    T *newArr = new T[newCapacity];

    for (int i = 0; i < size; i++)
    {
        newArr[i] = arr[i];
    }

    delete[] arr;

    arr = newArr;
    capacity = newCapacity;
}

// Append an element
template <typename T>
void DynamicArray<T>::append(const T &data)
{
    if (size == capacity)
        resize();

    arr[size] = data;
    size++;
}
template <typename T>
T &DynamicArray<T>::operator[](int index)
{
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid array index");

    return arr[index];
}

// Read-only subscript operator
template <typename T>
const T &DynamicArray<T>::operator[](int index) const
{
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid array index");

    return arr[index];
}
template <typename T>
int DynamicArray<T>::getSize() const
{
    return size;
}
template <typename T>
int DynamicArray<T>::getCapacity() const
{
    return capacity;
}