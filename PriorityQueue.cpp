#pragma once
#include "PriorityQueue.h"


template<typename Elem>
void PriorityQueue<Elem>::push(int priority, const Elem& val) {
    heap.push({priority, val});
}

template<typename Elem>
Elem PriorityQueue<Elem>::pop() {
    return heap.pop().value;
}

template<typename Elem>
Elem PriorityQueue<Elem>::top() const {
    return heap.top().value;
}

template<typename Elem>
int PriorityQueue<Elem>::size() const {
    return heap.size();
}

template<typename Elem>
bool PriorityQueue<Elem>::empty() const {
    return heap.empty();
}
