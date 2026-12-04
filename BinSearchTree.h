#pragma once
#include <utility>
#include <vector>

template<typename t>
class BinSearchTree;

template<typename t>
class Node {
private:
    friend class BinSearchTree<t>;
    t x;
    Node* l = nullptr;
    Node* r = nullptr;

    void insert1(t val);
    std::pair<t, bool> get_second_max1(Node* root);

public:
    Node(t x);
    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;
    ~Node();

    void insert(t val);
    t get_second_max();
};

template<typename t>
class BinSearchTree {
private:
    Node<t>* root = nullptr;

    Node<t>* erase(Node<t>* node, t val);

public:
    BinSearchTree() = default;
    BinSearchTree(const BinSearchTree&) = delete;
    BinSearchTree& operator=(const BinSearchTree&) = delete;
    ~BinSearchTree();

    void insert(t val);
    t get_second_max();
    bool find(const t& val) const;
    void erase(t val);
    t get_root() const;
    t get(const t& val) const;
    std::vector<t> get_all() const;
};

#include "BinSearchTree.cpp"