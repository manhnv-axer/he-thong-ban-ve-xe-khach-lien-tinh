#pragma once

template <typename T>
struct DynamicArray {
    T* data = nullptr;
    int count = 0;
    int capacity = 0;

    void resize();
    void add(const T& item);
    void freeMemory();
};
