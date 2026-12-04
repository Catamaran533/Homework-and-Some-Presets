#pragma once
#include <vector>
#include <functional>
#include <utility>
#include "BinSearchTree.h"


template<typename key, typename val>
class UnorderedMap {
private:
    //создал только для того чтобы пары можно было бы сравнивать только по ключу
    //просто у значения может быть не попределен оператор сравнения(например это какой-нибудь хеш взятый по модулю)
    //(P.S. мне лень писать .first или .second каждый раз у пары)
    //+ второе значение может быть абсолютно любым в этой структуре, и BinSearchTree будет сравнивать их
    //только по ключу, что удобно.
    struct Elem {
        key k;
        val value;
        bool operator < (const Elem& other) const {
            return k < other.k;
        }
        bool operator == (const Elem& other) const {
            return k == other.k;
        }
    };

    std::hash<key> hasher;
    int buckets = 8;
    int count = 0;

    std::vector<std::vector<Elem>> v;
    std::vector<BinSearchTree<Elem>> trees;
    std::vector<int> tree_sizes;

    int get_bucket_idx(const key& k, int buckets_cnt) const;
    int find_idx_in_bucket(const key& k, int bucket) const;

    void make_tree(int bucket);
    void make_vector(int bucket);
    void rebuild();

public:
    UnorderedMap();
    ~UnorderedMap();
    void insert(const key& new_key, const val& new_val);
    bool contains(const key& new_key) const;
    bool contains(const key& new_key, const val& new_val) const;
    void erase(const key& new_key);
    void erase(const key& new_key, const val& new_val);
    val get(const key& k) const;
    int size() const;
    bool empty() const;
    void clear();
    void update(const key& k, const val& new_val);
    std::vector<std::pair<key, val>> get_all() const;
};


#include "UnorderedMap.cpp"