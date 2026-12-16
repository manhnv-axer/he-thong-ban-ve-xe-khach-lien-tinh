#include "DynamicArray.h"
template <typename T>
void DynamicArray<T>::resize() {
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    T* newData = new T[newCapacity];
    for (int i = 0; i < count; i++) newData[i] = data[i];
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

template <typename T>
void DynamicArray<T>::add(const T& item) {
    if (count >= capacity) resize();
    data[count++] = item;
}

template <typename T>
void DynamicArray<T>::freeMemory() {
    delete[] data;
    data = nullptr;
    count = capacity = 0;
}
#include "../User/User.h"
template struct DynamicArray<User>;
#include "../Seat/Seat.h"
template struct DynamicArray<SeatMap>;
