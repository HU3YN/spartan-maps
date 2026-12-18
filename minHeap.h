#ifndef MINHEAP_H
#define MINHEAP_H

#include <string>
#include <utility>
#include <vector>

class EmptyHeapException {
    std::string msg;
public:
    EmptyHeapException(const std::string& message) {
        msg = message;
    }

    std::string getMessage() const {
        return msg;
    }
};

template <typename T>
class MinHeap {
    std::vector<T> items;

    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!(items[i] < items[parent])) {
                return;
            }
            std::swap(items[i], items[parent]);
            i = parent;
        }
    }

    void siftDown(int i) {
        int n = static_cast<int>(items.size());
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;
            if (left < n && items[left] < items[smallest]) {
                smallest = left;
            }
            if (right < n && items[right] < items[smallest]) {
                smallest = right;
            }
            if (smallest == i) {
                return;
            }
            std::swap(items[i], items[smallest]);
            i = smallest;
        }
    }

    void buildHeap() {
        for (int i = static_cast<int>(items.size()) / 2 - 1; i >= 0; i--) {
            siftDown(i);
        }
    }

public:
    MinHeap() {
    }

    MinHeap(std::vector<T> initial) {
        items = std::move(initial);
        buildHeap();
    }

    bool isEmpty() const {
        return items.empty();
    }

    int size() const {
        return static_cast<int>(items.size());
    }

    void push(const T& item) {
        items.push_back(item);
        siftUp(static_cast<int>(items.size()) - 1);
    }

    T pop() {
        if (items.empty()) {
            throw EmptyHeapException("pop() called on an empty heap");
        }
        T smallest = items[0];
        items[0] = items.back();
        items.pop_back();
        if (!items.empty()) {
            siftDown(0);
        }
        return smallest;
    }

    T& top() {
        if (items.empty()) {
            throw EmptyHeapException("top() called on an empty heap");
        }
        return items[0];
    }
};

#endif
