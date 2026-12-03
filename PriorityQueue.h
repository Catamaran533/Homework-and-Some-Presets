#pragma once
#include "Heap.h"

template<typename Elem>
class PriorityQueue {
private:
    //решил выбрать за основу именно heap, так как куча позволяет быстро добавлять и получать элементы,
    //параллельно извлекая мин элемент
    //структуру Item написал только для того, чтобы обойти ограничение на обязательный оператор <
    //у некоторых структур данных(в том числе самопсиных)
    struct Item {
        int priority;
        Elem value;

        bool operator < (const Item& other) const {
            return priority < other.priority;
        }
    };
    Heap<Item> heap;

public:
    PriorityQueue();
    ~PriorityQueue();
    void push(int priority, const Elem& val);
    Elem top() const;
    Elem pop();
    int size() const;
    bool empty() const;
    void merge(PriorityQueue& other);
};

#include "PriorityQueue.cpp"