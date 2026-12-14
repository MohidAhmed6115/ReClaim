/** @brief Doubles the array's capacity and copies the existing elements into the new storage. */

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

/**
 * @brief Adds a copy of a value to the end of the array, growing it if full.
 * @param data Value to append.
 */
template <typename T>
void DynamicArray<T>::append(const T &data)
{
    if (size == capacity)
        resize();

    arr[size] = data;
    size++;
}
/**
 * @brief Provides read and write access to an element.
 * @param index Zero-based position of the element.
 * @return A reference to the stored element.
 * @throws std::out_of_range If index is outside the stored elements.
 */
template <typename T>
T &DynamicArray<T>::operator[](int index)
{
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid array index");

    return arr[index];
}

/**
 * @brief Provides read-only access to an element of a const array.
 * @param index Zero-based position of the element.
 * @return A const reference to the stored element.
 * @throws std::out_of_range If index is outside the stored elements.
 */
template <typename T>
const T &DynamicArray<T>::operator[](int index) const
{
    if (index < 0 || index >= size)
        throw std::out_of_range("Invalid array index");

    return arr[index];
}
/**
 * @brief Gets the number of elements currently stored.
 * @return The number of stored elements.
 */
template <typename T>
int DynamicArray<T>::getSize() const
{
    return size;
}
/**
 * @brief Gets the total number of allocated slots.
 * @return The number of elements the array can hold before it grows.
 */
template <typename T>
int DynamicArray<T>::getCapacity() const
{
    return capacity;
}
