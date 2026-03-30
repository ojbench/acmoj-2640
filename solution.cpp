#pragma once

#include <iostream>
#include <memory>
#include <optional>

template <typename T>
class DoublyLinkedList {
private:
    // Node structure definition
    struct Node {
        std::optional<T> value;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;

        Node() {}

        Node(const T& val) : value(val), next(nullptr) {}
    };

    std::shared_ptr<Node> head;
    std::weak_ptr<Node> tail;
    size_t length;

public:
    // Iterator class
    class iterator {
    private:
        std::shared_ptr<Node> current;

    public:
        iterator(std::shared_ptr<Node> node) : current(node) {}

        // Dereference operator to get value
        T& operator*() {
            // 注：对空迭代器调用此函数是未定义行为，测试数据中不会出现
            // TODO(student)
            return current->value.value();
        }

        // Post-increment operator
        iterator operator++(int) {
            // 注：对空迭代器调用此函数是未定义行为，测试数据中不会出现
            // TODO(student)
            iterator it(current);
            current = current->next;
            return it;
        }

        bool has_value() const {
            return current->value.has_value();
        }

        // Equality operators
        bool operator==(const iterator& other) const {
            // 注：比较属于不同容器的非空迭代器是未定义行为，测试数据中不会出现
            // TODO(student)
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            // TODO(student)
            return current != other.current;
        }
    };

    // Constructor
    DoublyLinkedList() : length(0) {
        head = std::make_shared<Node>();
        std::shared_ptr<Node> tail_node = std::make_shared<Node>();
        head->next = tail_node;
        tail_node->prev = std::weak_ptr<Node>(head);
        tail = std::weak_ptr<Node>(tail_node);
    }

    // No destructor needed, memory managed by shared_ptr

    // Check if list is empty
    bool empty() const {
        return length == 0;
    }

    // Get the size of the list
    size_t size() const {
        return length;
    }

    // Add element to the front
    void push_front(const T& value) {
        // TODO(student)
        std::shared_ptr new_node = std::make_shared<Node>(value);
        std::shared_ptr next_node = head->next;
        next_node->prev = std::weak_ptr<Node>(new_node);
        new_node->next = next_node;
        head->next = new_node;
        new_node->prev = std::weak_ptr<Node>(head);
        length++;
    }

    // Add element to the back
    void push_back(const T& value) {
        // TODO(student)
        std::shared_ptr tail_node = tail.lock();
        std::shared_ptr prev_node = tail_node->prev.lock();
        std::shared_ptr new_node = std::make_shared<Node>(value);
        prev_node->next = new_node;
        new_node->prev = prev_node;
        new_node->next = tail_node;
        tail_node->prev = std::weak_ptr<Node>(new_node);
        length++;
    }

    // Remove and return the first element
    std::optional<T> pop_front() {
        if (!head) {
            return std::nullopt;
        }
        // TODO(student)
        std::shared_ptr<Node> del_node = head->next;
        std::shared_ptr<Node> next_node = head->next->next;
        next_node->prev = std::weak_ptr<Node>(head);
        head->next = next_node;
        length--;
        return del_node->value;
    }

    // Remove and return the last element
    std::optional<T> pop_back() {
        if (empty()) {
            return std::nullopt;
        }
        // TODO(student)
        std::shared_ptr tail_node = tail.lock();
        std::shared_ptr del_node = tail_node->prev.lock();
        std::shared_ptr prev_node = del_node->prev.lock();
        prev_node->next = tail_node;
        tail_node->prev = std::weak_ptr<Node>(prev_node);
        length--;
        return del_node->value;
    }

    // Iterators
    iterator begin() {
        return iterator(head->next);
    }

    iterator end() {
        return iterator(tail.lock());
    }
};