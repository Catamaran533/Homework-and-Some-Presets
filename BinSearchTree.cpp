#pragma once
#include "BinSearchTree.h"

template<typename t>
Node<t>::Node(t x) {
    this->x = x;
}

template<typename t>
Node<t>::~Node() {
    delete l;
    delete r;
}

template<typename t>
void Node<t>::insert1(t val) {
    if (x == val) {
        return;
    }
    if (val < x) {
        if (l == nullptr) {
            l = new Node(val);
        } else {
            l->insert1(val);
        }
    } else {
        if (r == nullptr) {
            r = new Node(val);
        } else {
            r->insert1(val);
        }
    }
}

template<typename t>
std::pair<t, bool> Node<t>::get_second_max1(Node* root) {
    if (root->r == nullptr) {
        if (root->l == nullptr) {
            return {t(), true};
        }

        Node* m = root->l;
        while (m->r != nullptr) {
            m = m->r;
        }
        return {m->x, false};
    }

    std::pair<t, bool> ans = get_second_max1(root->r);
    if (ans.second == true) {
        return {root->x, false};
    }
    return ans;
}

template<typename t>
void Node<t>::insert(t val) {
    insert1(val);
}

template<typename t>
t Node<t>::get_second_max() {
    std::pair<t, bool> ans = get_second_max1(this);
    if (ans.second == true) {
        throw "Error in method get_second_max: Impossible to call it if tree has less than two elements";
    }
    return ans.first;
}

template<typename t>
BinSearchTree<t>::~BinSearchTree() {
    delete root;
}

template<typename t>
void BinSearchTree<t>::insert(t val) {
    if (root == nullptr) {
        root = new Node<t>(val);
    } else {
        root->insert(val);
    }
}

template<typename t>
t BinSearchTree<t>::get_second_max() {
    if (root == nullptr) {
        throw "Error in method get_second_max: Impossible to call it if tree is empty";
    }
    return root->get_second_max();
}

template<typename t>
bool BinSearchTree<t>::find(const t& val) const {
    Node<t>* node = root;
    while (node != nullptr and node->x != val) {
        if (val < node->x) {
            node = node->l;
        } else {
            node = node->r;
        }
    }
    return node != nullptr;
}


template<typename t>
Node<t>* BinSearchTree<t>::erase(Node<t>* node, t val) {
    if (node == nullptr) {
        throw "Error in method erase: Impossible to call it if element isn't in tree";
    }
    if (val < node->x) {
        node->l = erase(node->l, val);
    } else if (not (node->x == val)) {
        node->r = erase(node->r, val);
    } else if (node->l != nullptr and node->r != nullptr) {

        Node<t>* m = node->r;
        while (m->l != nullptr) {
            m = m->l;
        }

        node->x = m->x;
        node->r = erase(node->r, node->x);

    } else {

        Node<t>* m;
        if (node->l == nullptr) {
            m = node->r;
        } else {
            m = node->l;
        }

        node->l = nullptr;
        node->r = nullptr;
        delete node;

        return m;
    }

    return node;

}

template<typename t>
void BinSearchTree<t>::erase(t val) {
    root = erase(root, val);
}

template<typename t>
t BinSearchTree<t>::get_root() const {
    if (root == nullptr) {
        throw "Error in method get_root: Impossible to call it if tree is empty";
    }
    return root->x;
}

template<typename t>
t BinSearchTree<t>::get(const t& val) const {
    Node<t>* node = root;
    while (node != nullptr and node->x != val) {
        if (val < node->x) {
            node = node->l;
        } else {
            node = node->r;
        }
    }
    if (node == nullptr) {
        throw "Error in method get: Impossible to call it if element isn't in tree";
    }
    return node->x;
}

template<typename t>
std::vector<t> BinSearchTree<t>::get_all() const {
    std::vector<Node<t>*> nodes;
    if (root != nullptr) {
        nodes.push_back(root);
    }
    std::vector<t> ans;
    for (int i = 0; i < (int)(nodes.size()); i++) {
        ans.push_back(nodes[i]->x);
        if (nodes[i]->l != nullptr) {
            nodes.push_back(nodes[i]->l);
        }
        if (nodes[i]->r != nullptr) {
            nodes.push_back(nodes[i]->r);
        }
    }
    return ans;
}