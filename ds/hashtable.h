#pragma once
#include <string>

using namespace std;
const int TABLE_SIZE = 10007;

struct HashNode {
    string key;
    int value;
    HashNode *next;
};

struct HashTable {
    HashNode *buckets[TABLE_SIZE];

    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            buckets[i] = nullptr;
        }
    }

    int hashFunction(const string &key) const {
        unsigned long hash = 5381;
        for (char c : key) {
            hash = hash * 33 + c;
        }
        return hash % TABLE_SIZE;
    }

    void insert(const string &key, int value) {
        int idx = hashFunction(key);
        HashNode *curr = buckets[idx];
        while (curr!=nullptr) {
            if(curr->key == key) {
                curr->value = value;
                return;
            }
            curr = curr->next;
        }
        HashNode *newNode = new HashNode{key, value, buckets[idx]};
        buckets[idx] = newNode;
    }

    bool find(const string &key, int &outValue) const {
        int idx = hashFunction(key);
        HashNode *curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->key == key) {
                outValue = curr->value;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool remove(const string &key) {
        int idx = hashFunction(key);
        HashNode *curr = buckets[idx];
        HashNode *prev = nullptr;
        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) {
                    buckets[idx] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void clear() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            HashNode *curr = buckets[i];
            while (curr != nullptr) {
                HashNode *temp = curr;
                curr = curr->next;
                delete temp;
            }
            buckets[i] = nullptr;
        }
    }
};
