#pragma once 

using namespace std;

template <typename T>
struct DynamicArray{
    T *data;
    int size;
    int capacity;

    DynamicArray(int initCap = 4) {
        size = 0;
        capacity = (initCap > 0) ? initCap : 4;
        data = new T[capacity];
    }

    void pushBack(const T &val) {
        if (data == nullptr) {
            capacity = 4;
            data = new T[capacity];
        }
        if(size == capacity) {
            int newCap = capacity * 2;
            T *newData = new T[newCap];
            for (int i = 0; i < size; ++i) {
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
            capacity = newCap;
        }
        data[size++] = val;
    }

    bool removeAt(int index) {
        if(index < 0 || index >= size) {
            return false;
        }
        for(int i = index; i < size - 1; ++i) {
            data[i] = data[i + 1];
        }
        size--;
        return true;
    }

    void free() {
        if(data != nullptr) {
            delete[] data;
            data = nullptr;
        }
        size = 0;
        capacity = 0;
    }
};

