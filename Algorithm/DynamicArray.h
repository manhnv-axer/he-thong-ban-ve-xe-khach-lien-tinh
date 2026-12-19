#pragma once

// Mang dong tu gian no (tu cai dat, khong dung std::vector)
// Header-only template de dung chung cho moi kieu du lieu ma khong can khai bao explicit instantiation.
template <typename T>
struct DynamicArray {
    T* data = nullptr;
    int count = 0;
    int capacity = 0;

    DynamicArray() = default;

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    DynamicArray(DynamicArray&& other) noexcept
        : data(other.data), count(other.count), capacity(other.capacity) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            count = other.count;
            capacity = other.capacity;
            other.data = nullptr;
            other.count = 0;
            other.capacity = 0;
        }
        return *this;
    }

    ~DynamicArray() {
        freeMemory();
    }

    void resize() {
        int newCapacity = (capacity == 0) ? 8 : capacity * 2;
        T* newData = new T[newCapacity];
        for (int i = 0; i < count; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    void reserve(int newCapacity) {
        if (newCapacity <= capacity) return;
        T* newData = new T[newCapacity];
        for (int i = 0; i < count; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    void add(const T& item) {
        if (count >= capacity) resize();
        data[count++] = item;
    }

    bool removeAt(int index) {
        if (index < 0 || index >= count) return false;
        for (int i = index; i < count - 1; ++i) {
            data[i] = data[i + 1];
        }
        --count;
        return true;
    }

    void clear() {
        count = 0;
    }

    void freeMemory() {
        delete[] data;
        data = nullptr;
        count = 0;
        capacity = 0;
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }
    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }
};

// QuickSort tu cai dat (thay the std::sort)
template <typename T, typename Compare>
void quickSortImpl(T* arr, int left, int right, Compare cmp) {
    if (left >= right) return;
    int i = left;
    int j = right;
    T pivot = arr[left + (right - left) / 2];
    while (i <= j) {
        while (cmp(arr[i], pivot)) ++i;
        while (cmp(pivot, arr[j])) --j;
        if (i <= j) {
            T tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            ++i;
            --j;
        }
    }
    if (left < j) quickSortImpl(arr, left, j, cmp);
    if (i < right) quickSortImpl(arr, i, right, cmp);
}

template <typename T, typename Compare>
void sortArray(DynamicArray<T>& arr, Compare cmp) {
    if (arr.count > 1) {
        quickSortImpl(arr.data, 0, arr.count - 1, cmp);
    }
}
