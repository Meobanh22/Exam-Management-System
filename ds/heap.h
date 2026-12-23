#pragma once
template <typename T>
struct MaxCmp {
    bool operator()(const T& a, const T& b) const {
        return a > b;
    }
};
template <typename T>
struct MinCmp {
    bool operator()(const T& a, const T& b) const{
        return a < b;
    }
};
template <typename T, typename Compare = MaxCmp<T>>
struct Heap {
    T* data;
    int sz;
    int cap;
    Compare cmp;
    Heap(const Compare& c = Compare())
        : data(nullptr), sz(0), cap(0), cmp(c) {}
    Heap(const Heap& other)
        : data(nullptr), sz(other.sz), cap(other.cap), cmp(other.cmp) {
        if (cap > 0) {
            data = new T[cap];
            for (int i = 0; i < sz; ++i) data[i] = other.data[i];
        }
    }
    Heap& operator=(const Heap& other) {
        if (this != &other) {
            T* newData = nullptr;
            if (other.cap > 0) {
                newData = new T[other.cap];
                for (int i = 0; i < other.sz; ++i) newData[i] = other.data[i];
            }
            delete[] data;
            data = newData;
            sz = other.sz;
            cap = other.cap;
            cmp = other.cmp;
        }
        return *this;
    }
    ~Heap() {
        delete[] data;
    }
        void reserve(int newCap) {
        if (newCap <= cap) return;
        T* newData = new T[newCap];
        for (int i = 0; i < sz; ++i) newData[i] = data[i];
        delete[] data;
        data = newData;
        cap = newCap;
    }
    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!cmp(data[i], data[parent])) break;
            T tmp = data[i];
            data[i] = data[parent];
            data[parent] = tmp;
            i = parent;
        }
    }
    void siftDown(int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;
            if (left < sz && cmp(data[left], data[best])) best = left;
            if (right < sz && cmp(data[right], data[best])) best = right;
            if (best == i) break;
            T tmp = data[i];
            data[i] = data[best];
            data[best] = tmp;
            i = best;
        }
    }
    void push(const T& val) {
        if (sz == cap) reserve(cap == 0 ? 16 : cap * 2);
        data[sz] = val;
        siftUp(sz);
        ++sz;
    }
    bool pop() {
        if (sz == 0) return false;
        --sz;
        if (sz > 0) {
            data[0] = data[sz];
            siftDown(0);
        }
        return true;
    }
    const T& top() const {
        return data[0];
    }
    int size() const {
        return sz;
    }
    bool empty() const {
        return sz==0;
    }
    void clear(){
        sz = 0;
    }
};