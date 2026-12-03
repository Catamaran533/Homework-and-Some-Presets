#pragma once
#include <vector>
#include <functional>
#include <utility>


template<typename key, typename val>
class UnorderedMap {
private:
    std::hash<key> hasher;
    int buckets = 10;
    int count = 0;
    std::vector<std::vector<std::pair<key, val>>> v;
    int get_bucket_idx(const key& k, int buckets_cnt) const;
    int find_idx_in_bucket(const key& k, int bucket) const;
    void rebuild();

public:
    UnorderedMap();
    ~UnorderedMap();
    void insert(const key& new_key, const val& new_val);
    bool contains(const key& new_key) const;
    bool contains(const key& new_key, const val& new_val) const;
    void erase(const key& new_key);
    void erase(const key& new_key, const val& new_val);
    const val& get(const key& k) const;
    int size() const;
    bool empty() const;
    void clear();
    void update(const key& k, const val& new_val);
};


#include "UnorderedMap.cpp"
