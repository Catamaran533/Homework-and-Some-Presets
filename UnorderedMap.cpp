#pragma once
#include "UnorderedMap.h"


template<typename key, typename val>
UnorderedMap<key, val>::UnorderedMap() {
    v.resize(buckets);
    trees = std::vector<BinSearchTree<Elem>>(buckets);
    tree_sizes.resize(buckets);
}


template<typename key, typename val>
UnorderedMap<key, val>::~UnorderedMap() = default;


template<typename key, typename val>
int UnorderedMap<key, val>::get_bucket_idx(const key& k, int buckets_cnt) const {
    return hasher(k) % buckets_cnt;
}


template<typename key, typename val>
int UnorderedMap<key, val>::find_idx_in_bucket(const key& k, int bucket) const {
    for (int i = 0; i < (int)(v[bucket].size()); i++) {
        if (v[bucket][i].k == k) {
            return i;
        }
    }
    return -1;
}


template<typename key, typename val>
void UnorderedMap<key, val>::rebuild() {
    int new_buckets = buckets * 2;
    std::vector<std::vector<Elem>> new_v(new_buckets);
    for (int i = 0; i < buckets; i++) {
        if (tree_sizes[i] > 0) {
            make_vector(i);
        }
        for (const auto& p : v[i]) {
            new_v[get_bucket_idx(p.k, new_buckets)].push_back(p);
        }
    }
    v = std::move(new_v);
    buckets = new_buckets;
    trees = std::vector<BinSearchTree<Elem>>(buckets);
    tree_sizes.assign(buckets, 0);
    for (int i = 0; i < buckets; i++) {
        if (v[i].size() > 8) {
            make_tree(i);
        }
    }
}


template<typename key, typename val>
void UnorderedMap<key, val>::make_tree(int bucket) {
    for (const auto& p : v[bucket]) {
        trees[bucket].insert(p);
    }
    tree_sizes[bucket] = v[bucket].size();
    v[bucket].clear();
}


template<typename key, typename val>
void UnorderedMap<key, val>::make_vector(int bucket) {
    while (tree_sizes[bucket] > 0) {
        Elem e = trees[bucket].get_root();
        v[bucket].push_back(e);
        trees[bucket].erase(e);
        tree_sizes[bucket] -= 1;
    }
}


template<typename key, typename val>
void UnorderedMap<key, val>::insert(const key& new_key, const val& new_val) {
    if (contains(new_key)) {
        update(new_key, new_val);
        return;
    }
    if (count >= buckets) {
        rebuild();
    }
    int bucket = get_bucket_idx(new_key, buckets);
    if (tree_sizes[bucket] > 0) {
        trees[bucket].insert(Elem{new_key, new_val});
        tree_sizes[bucket] += 1;
    } else {
        v[bucket].push_back({new_key, new_val});
        if (v[bucket].size() > 8) {
            make_tree(bucket);
        }
    }
    count += 1;
}


template<typename key, typename val>
bool UnorderedMap<key, val>::contains(const key& new_key) const {
    int bucket = get_bucket_idx(new_key, buckets);
    if (tree_sizes[bucket] > 0) {
        return trees[bucket].find(Elem{new_key, val()});
    }
    return find_idx_in_bucket(new_key, bucket) != -1;
}


template<typename key, typename val>
bool UnorderedMap<key, val>::contains(const key& new_key, const val& new_val) const {
    int bucket = get_bucket_idx(new_key, buckets);
    if (tree_sizes[bucket] > 0) {
        return contains(new_key) and get(new_key) == new_val;
    }
    int idx = find_idx_in_bucket(new_key, bucket);
    return idx != -1 and v[bucket][idx].value == new_val;
}


template<typename key, typename val>
void UnorderedMap<key, val>::erase(const key& new_key) {
    if (not contains(new_key)) {
        throw "Error in method erase: Impossible to call it if key isn't in map";
    }
    int bucket = get_bucket_idx(new_key, buckets);
    if (tree_sizes[bucket] > 0) {
        trees[bucket].erase(Elem{new_key, val()});
        tree_sizes[bucket] -= 1;
        count -= 1;
        if (tree_sizes[bucket] < 6) {
            make_vector(bucket);
        }
        return;
    }
    int idx = find_idx_in_bucket(new_key, bucket);
    std::swap(v[bucket][idx], v[bucket].back());
    v[bucket].pop_back();
    count -= 1;
}


template<typename key, typename val>
void UnorderedMap<key, val>::erase(const key& new_key, const val& new_val) {
    if (not contains(new_key, new_val)) {
        throw "Error in method erase: Impossible to call it if pair isn't in map";
    }
    erase(new_key);
}


template<typename key, typename val>
int UnorderedMap<key, val>::size() const {
    return count;
}


template<typename key, typename val>
bool UnorderedMap<key, val>::empty() const {
    return count == 0;
}


template<typename key, typename val>
val UnorderedMap<key, val>::get(const key& k) const {
    int bucket = get_bucket_idx(k, buckets);
    if (tree_sizes[bucket] > 0) {
        return trees[bucket].get(Elem{k, val()}).value;
    }
    int idx = find_idx_in_bucket(k, bucket);
    if (idx == -1) {
        throw "Error in method get: Impossible to call it if key isn't in map";
    }
    return v[bucket][idx].value;
}


template<typename key, typename val>
void UnorderedMap<key, val>::clear() {
    for (auto& bucket : v) {
        bucket.clear();
    }
    trees = std::vector<BinSearchTree<Elem>>(buckets);
    tree_sizes.assign(buckets, 0);
    count = 0;
}


template<typename key, typename val>
void UnorderedMap<key, val>::update(const key& k, const val& new_val) {
    int bucket = get_bucket_idx(k, buckets);
    if (tree_sizes[bucket] > 0) {
        if (not contains(k)) {
            throw "Error in method update: Impossible to call it if key isn't in map";
        }
        trees[bucket].erase(Elem{k, val()});
        trees[bucket].insert(Elem{k, new_val});
        return;
    }
    int idx = find_idx_in_bucket(k, bucket);
    if (idx == -1) {
        throw "Error in method update: Impossible to call it if key isn't in map";
    }
    v[bucket][idx].value = new_val;
}


template<typename key, typename val>
std::vector<std::pair<key, val>> UnorderedMap<key, val>::get_all() const {
    std::vector<std::pair<key, val>> ans;
    for (int i = 0; i < buckets; i += 1) {
        for (const auto& elem : v[i]) {
            ans.push_back({elem.k, elem.value});
        }
        for (const auto& elem : trees[i].get_all()) {
            ans.push_back({elem.k, elem.value});
        }
    }
    return ans;
}