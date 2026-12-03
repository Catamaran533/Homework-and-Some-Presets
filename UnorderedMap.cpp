#pragma once
#include "UnorderedMap.h"


template<typename key, typename val>
UnorderedMap<key, val>::UnorderedMap() {
    v.resize(buckets);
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
        if (v[bucket][i].first == k) {
            return i;
        }
    }
    return -1;
}


template<typename key, typename val>
void UnorderedMap<key, val>::rebuild() {
    int new_buckets = buckets * 2;
    std::vector<std::vector<std::pair<key, val>>> new_v(new_buckets);
    for (int i = 0; i < buckets; i++) {
        for (const auto& p : v[i]) {
            new_v[get_bucket_idx(p.first, new_buckets)].push_back(p);
        }
    }
    v = std::move(new_v);
    buckets = new_buckets;
}


template<typename key, typename val>
void UnorderedMap<key, val>::insert(const key& new_key, const val& new_val) {
    int bucket = get_bucket_idx(new_key, buckets);
    int idx = find_idx_in_bucket(new_key, bucket);
    if (idx != -1) {
        v[bucket][idx].second = new_val;
        return;
    }
    if (count >= buckets) {
        rebuild();
        bucket = get_bucket_idx(new_key, buckets);
    }
    v[bucket].push_back({new_key, new_val});
    count += 1;
}


template<typename key, typename val>
bool UnorderedMap<key, val>::contains(const key& new_key) const {
    return find_idx_in_bucket(new_key, get_bucket_idx(new_key, buckets)) != -1;
}


template<typename key, typename val>
bool UnorderedMap<key, val>::contains(const key& new_key, const val& new_val) const {
    int bucket = get_bucket_idx(new_key, buckets);
    int idx = find_idx_in_bucket(new_key, bucket);
    return idx != -1 and v[bucket][idx].second == new_val;
}


template<typename key, typename val>
void UnorderedMap<key, val>::erase(const key& new_key) {
    int bucket = get_bucket_idx(new_key, buckets);
    int idx = find_idx_in_bucket(new_key, bucket);
    if (idx == -1) {
        return;
    }
    std::swap(v[bucket][idx], v[bucket].back());
    v[bucket].pop_back();
    count -= 1;
}


template<typename key, typename val>
void UnorderedMap<key, val>::erase(const key& new_key, const val& new_val) {
    int bucket = get_bucket_idx(new_key, buckets);
    int idx = find_idx_in_bucket(new_key, bucket);
    if (idx == -1 or not (v[bucket][idx].second == new_val)) {
        return;
    }
    std::swap(v[bucket][idx], v[bucket].back());
    v[bucket].pop_back();
    count -= 1;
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
const val& UnorderedMap<key, val>::get(const key& k) const {
    int bucket = get_bucket_idx(k, buckets);
    int idx = find_idx_in_bucket(k, bucket);
    if (idx == -1) {
        throw "Error in method get: Impossible to call it if key isn't in map";
    }
    return v[bucket][idx].second;
}


template<typename key, typename val>
void UnorderedMap<key, val>::clear() {
    for (auto& bucket : v) {
        bucket.clear();
    }
    count = 0;
}


template<typename key, typename val>
void UnorderedMap<key, val>::update(const key& k, const val& new_val) {
    int bucket = get_bucket_idx(k, buckets);
    int idx = find_idx_in_bucket(k, bucket);
    if (idx == -1) {
        throw "Error in method update: Impossible to call it if key isn't in map";
    }
    v[bucket][idx].second = new_val;
}