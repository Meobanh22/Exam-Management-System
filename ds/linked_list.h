#pragma once

// ============================================================================
// ds/linked_list.h - Danh sách liên kết đôi (Doubly Linked List)
//
//  - Mỗi nút có con trỏ prev/next nên đi tới/lui đều O(1).
//  - Giữ cả head và tail: pushBack / pushFront / remove(node) đều O(1).
//  - Rule of Three: có copy constructor, operator= (sao chép sâu) và destructor,
//    nên có thể lồng vào struct khác mà không bị double free.
//
//  Dùng trong module Ngân hàng câu hỏi (modules/exam_bank.cpp):
//    + lưu danh sách câu hỏi của từng nút trong cây phân loại,
//    + làm "đề thi" để thí sinh chuyển qua lại giữa các câu hỏi.
// ============================================================================

template <typename T>
struct ListNode {
    T data;
    ListNode* prev;
    ListNode* next;

    explicit ListNode(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

template <typename T>
struct DoublyLinkedList {
    ListNode<T>* head;
    ListNode<T>* tail;
    int count;

    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    DoublyLinkedList(const DoublyLinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        copyFrom(other);
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~DoublyLinkedList() {
        clear();
    }

    int size() const {
        return count;
    }

    bool empty() const {
        return count == 0;
    }

    // Thêm vào cuối danh sách - O(1). Trả về nút vừa tạo.
    ListNode<T>* pushBack(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        node->prev = tail;
        if (tail != nullptr) {
            tail->next = node;
        } else {
            head = node;
        }
        tail = node;
        ++count;
        return node;
    }

    // Thêm vào đầu danh sách - O(1).
    ListNode<T>* pushFront(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        node->next = head;
        if (head != nullptr) {
            head->prev = node;
        } else {
            tail = node;
        }
        head = node;
        ++count;
        return node;
    }

    // Chèn ngay sau nút pos - O(1). pos == nullptr thì chèn vào đầu danh sách.
    ListNode<T>* insertAfter(ListNode<T>* pos, const T& value) {
        if (pos == nullptr) return pushFront(value);
        if (pos == tail) return pushBack(value);
        ListNode<T>* node = new ListNode<T>(value);
        node->prev = pos;
        node->next = pos->next;
        pos->next->prev = node;
        pos->next = node;
        ++count;
        return node;
    }

    // Gỡ và giải phóng một nút đã biết địa chỉ - O(1).
    // node phải thuộc danh sách này. Trả về false nếu node == nullptr.
    bool remove(ListNode<T>* node) {
        if (node == nullptr) return false;
        if (node->prev != nullptr) {
            node->prev->next = node->next;
        } else {
            head = node->next;
        }
        if (node->next != nullptr) {
            node->next->prev = node->prev;
        } else {
            tail = node->prev;
        }
        delete node;
        --count;
        return true;
    }

    // Nút ở vị trí index (0-based), nullptr nếu ngoài khoảng.
    // Đi từ đầu hoặc từ cuối tùy phía nào gần hơn nên tối đa ~ n/2 bước.
    ListNode<T>* at(int index) const {
        if (index < 0 || index >= count) return nullptr;
        ListNode<T>* cur;
        if (index < count / 2) {
            cur = head;
            for (int i = 0; i < index; ++i) cur = cur->next;
        } else {
            cur = tail;
            for (int i = count - 1; i > index; --i) cur = cur->prev;
        }
        return cur;
    }

    // Truy cập theo chỉ số (không kiểm tra biên - dùng at() nếu cần an toàn).
    T& operator[](int index) {
        return at(index)->data;
    }

    const T& operator[](int index) const {
        return at(index)->data;
    }

    void clear() {
        ListNode<T>* cur = head;
        while (cur != nullptr) {
            ListNode<T>* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

private:
    void copyFrom(const DoublyLinkedList& other) {
        for (ListNode<T>* p = other.head; p != nullptr; p = p->next) {
            pushBack(p->data);
        }
    }
};
