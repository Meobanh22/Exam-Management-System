#pragma once

#include <string>
#include "linked_list.h"

// ============================================================================
// ds/tree.h - Cây tổng quát (nhiều nhánh) dùng để phân loại dữ liệu
//
//  - Mỗi nút có một khóa (key) kiểu chuỗi và một DoublyLinkedList<T> chứa các
//    phần tử thuộc nút đó. Các nút con được nối theo kiểu "con đầu - anh em kế".
//  - Truy cập nút bằng đường dẫn "A/B/C" (find / insertPath).
//
//  Dùng trong module Ngân hàng câu hỏi để phân loại câu hỏi theo nhiều môn:
//      ROOT -> <subjectID> -> <độ khó> -> danh sách câu hỏi
//
//  Tree không cho sao chép (cây sở hữu các nút con); muốn dùng lại hãy truyền
//  tham chiếu/con trỏ.
// ============================================================================

template <typename T>
struct TreeNode {
    std::string key;
    TreeNode* parent;
    TreeNode* firstChild;
    TreeNode* lastChild;
    TreeNode* nextSibling;
    int childCount;
    DoublyLinkedList<T> items;

    explicit TreeNode(const std::string& k, TreeNode* p = nullptr)
        : key(k), parent(p), firstChild(nullptr), lastChild(nullptr),
          nextSibling(nullptr), childCount(0) {}

    TreeNode(const TreeNode&) = delete;
    TreeNode& operator=(const TreeNode&) = delete;

    ~TreeNode() {
        TreeNode* child = firstChild;
        while (child != nullptr) {
            TreeNode* nextChild = child->nextSibling;
            delete child;
            child = nextChild;
        }
    }

    // Tìm nút con theo khóa - O(số con). Không thấy trả về nullptr.
    TreeNode* findChild(const std::string& childKey) const {
        for (TreeNode* c = firstChild; c != nullptr; c = c->nextSibling) {
            if (c->key == childKey) return c;
        }
        return nullptr;
    }

    // Thêm nút con vào cuối (giữ thứ tự tạo) - O(1). Không kiểm tra trùng khóa.
    TreeNode* addChild(const std::string& childKey) {
        TreeNode* node = new TreeNode(childKey, this);
        if (lastChild != nullptr) {
            lastChild->nextSibling = node;
        } else {
            firstChild = node;
        }
        lastChild = node;
        ++childCount;
        return node;
    }

    // Trả về nút con có khóa childKey, chưa có thì tạo mới.
    TreeNode* getOrAddChild(const std::string& childKey) {
        TreeNode* c = findChild(childKey);
        return c != nullptr ? c : addChild(childKey);
    }

    // Nút con thứ index (0-based theo thứ tự tạo), nullptr nếu ngoài khoảng.
    TreeNode* childAt(int index) const {
        if (index < 0 || index >= childCount) return nullptr;
        TreeNode* c = firstChild;
        for (int i = 0; i < index; ++i) c = c->nextSibling;
        return c;
    }

    bool isLeaf() const {
        return firstChild == nullptr;
    }

    // Tổng số phần tử trong nhánh gốc là nút này (duyệt DFS).
    int countItems() const {
        int total = items.size();
        for (TreeNode* c = firstChild; c != nullptr; c = c->nextSibling) {
            total += c->countItems();
        }
        return total;
    }
};

template <typename T>
struct Tree {
    TreeNode<T>* root;

    Tree() : root(new TreeNode<T>("ROOT")) {}

    Tree(const Tree&) = delete;
    Tree& operator=(const Tree&) = delete;

    ~Tree() {
        delete root;
    }

    // Xóa toàn bộ cây, chỉ còn nút gốc rỗng.
    void clear() {
        delete root;
        root = new TreeNode<T>("ROOT");
    }

    // Tìm nút theo đường dẫn "A/B/C" tính từ gốc ("" = gốc). Không thấy trả về nullptr.
    TreeNode<T>* find(const std::string& path) const {
        TreeNode<T>* cur = root;
        size_t pos = 0;
        std::string token;
        while (cur != nullptr && nextToken(path, pos, token)) {
            cur = cur->findChild(token);
        }
        return cur;
    }

    // Đi theo đường dẫn, tạo các nút còn thiếu. Trả về nút cuối.
    TreeNode<T>* insertPath(const std::string& path) {
        TreeNode<T>* cur = root;
        size_t pos = 0;
        std::string token;
        while (nextToken(path, pos, token)) {
            cur = cur->getOrAddChild(token);
        }
        return cur;
    }

    // Duyệt DFS tiền thứ tự: gọi visit(node, depth) cho mọi nút (trừ gốc).
    // visit là hàm hoặc functor có dạng void(TreeNode<T>*, int).
    template <typename Visitor>
    void preorder(Visitor& visit) const {
        preorderFrom(root, 0, visit);
    }

private:
    // Lấy phần tử kế tiếp của đường dẫn (cách nhau bởi '/'), bỏ qua phần rỗng.
    static bool nextToken(const std::string& path, size_t& pos, std::string& token) {
        while (pos < path.size() && path[pos] == '/') ++pos;
        if (pos >= path.size()) return false;
        size_t start = pos;
        while (pos < path.size() && path[pos] != '/') ++pos;
        token = path.substr(start, pos - start);
        return true;
    }

    template <typename Visitor>
    static void preorderFrom(TreeNode<T>* node, int depth, Visitor& visit) {
        for (TreeNode<T>* c = node->firstChild; c != nullptr; c = c->nextSibling) {
            visit(c, depth);
            preorderFrom(c, depth + 1, visit);
        }
    }
};
