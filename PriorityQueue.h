#pragma once
#include "Heap.h"

template<typename Elem>
class PriorityQueue {
private:
    struct Item {
        int priority;
        Elem value;

        bool operator < (const Item& other) const {
            return priority < other.priority;
        }
    };
    Heap<Item> heap;

public:
    void push(int priority, const Elem& val);
    Elem top() const;
    Elem pop();
    int size() const;
    bool empty() const;
};

#include "PriorityQueue.cpp"