#pragma once
#include "PriorityQueue.h"


template<typename Elem>
PriorityQueue<Elem>::PriorityQueue() = default;


template<typename Elem>
PriorityQueue<Elem>::~PriorityQueue() = default;


template<typename Elem>
void PriorityQueue<Elem>::push(int priority, const Elem& val) {
    heap.push({priority, val});
}

template<typename Elem>
Elem PriorityQueue<Elem>::pop() {
    if (empty()) {
        throw "Error in method pop: Impossible to call it if queue is empty";
    }
    return heap.pop().value;
}


template<typename Elem>
Elem PriorityQueue<Elem>::top() const {
    if (empty()) {
        throw "Error in method top: Impossible to call it if queue is empty";
    }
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


template<typename Elem>
void PriorityQueue<Elem>::merge(PriorityQueue& other) {
    while (not other.empty()) {
        heap.push(other.heap.pop());
    }
}