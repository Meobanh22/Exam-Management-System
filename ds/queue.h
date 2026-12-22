#pragma once
template <typename T>
struct Queue {
    T* data;
    int head; 
    int tail; 
    int sz;   
    int cap;  
    Queue() : data(nullptr), head(0), tail(0), sz(0), cap(0) {}
    Queue(const Queue& other)
        : data(nullptr), head(0), tail(0), sz(other.sz), cap(other.cap) {
        if (cap > 0) {
            data = new T[cap];
            for (int i = 0; i < sz; ++i) {
                int idx = (other.head + i) % other.cap;
                data[i] = other.data[idx];
            }
            head = 0;
            tail = sz % cap;
        }
    }
    Queue& operator=(const Queue& other) {
        if (this != &other) {
            T* newData = nullptr;
            int newTail = 0;
            if (other.cap > 0) {
                newData = new T[other.cap];
                for (int i = 0; i < other.sz; ++i) {
                    int idx = (other.head + i) % other.cap;
                    newData[i] = other.data[idx];
                }
                newTail = other.sz % other.cap;
            }
            delete[] data;
            data = newData;
            head = 0;
            tail = newTail;
            sz = other.sz;
            cap = other.cap;
        }
        return *this;
    }
    ~Queue() {
        delete[] data;
    }
        void reserve(int newCap) {
        if (newCap <= cap) return;
        T* newData = new T[newCap];
        for (int i = 0; i < sz; ++i) {
            int idx = (head + i) % cap;
            newData[i] = data[idx];
        }
        delete[] data;
        data = newData;
        head = 0;
        tail = sz;
        cap = newCap;
    }
    void push(const T& val) {
        if (sz == cap) {
            reserve(cap == 0 ? 16 : cap * 2);
        }
        data[tail] = val;
        tail = (tail + 1) % cap;
        ++sz;
    }
    bool pop(T& outVal) {
        if (sz == 0) return false;
        outVal = data[head];
        head = (head + 1) % cap;
        --sz;
        return true;
    }
    bool peek(T& outVal) const {
        if (sz == 0) return false;
        outVal = data[head];
        return true;
    }
    int size() const{
        return sz == 0;
    }
    bool empty() const {
        return sz == 0;
    }
    void clear() {
        head = 0;
        tail = 0;
        sz = 0;
    }
};