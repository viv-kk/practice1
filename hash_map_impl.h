#ifndef HASH_MAP_IMPL_H
#define HASH_MAP_IMPL_H

#include "hash_map.h"

template<typename K, typename V>
HashMap<K, V>::Node::Node(const K& k, const V& v) : key(k), value(v), next(nullptr) {}

//констр копирования
template<typename K, typename V>
HashMap<K, V>::HashMap(const HashMap& other) 
    : bucket_count(other.bucket_count), item_count(0) {
    //инициализация связных списков
    for (size_t i = 0; i < bucket_count; i++) {
        buckets.push_back(nullptr);//пустые
    }
    //коопируем все элементы из other
    auto other_items = other.items();
    for (size_t i = 0; i < other_items.size(); i++) {
        put(other_items[i].first, other_items[i].second);
    }
}
//оператор присваивания
template<typename K, typename V>
HashMap<K, V>& HashMap<K, V>::operator=(const HashMap& other) {
    if (this != &other) {
        clear();
        bucket_count = other.bucket_count;//новый размер
        item_count = 0;
        //и нициализация св списков
        buckets.clear();
        for (size_t i = 0; i < bucket_count; i++) {
            buckets.push_back(nullptr);
        }
        //копируем
        auto other_items = other.items();
        for (size_t i = 0; i < other_items.size(); i++) {
            put(other_items[i].first, other_items[i].second);
        }
    }
    return *this;
}

//конст перемещения
template<typename K, typename V>
HashMap<K, V>::HashMap(HashMap&& other) noexcept 
    : buckets(std::move(other.buckets)), 
      bucket_count(other.bucket_count), 
      item_count(other.item_count) {
    other.bucket_count = 0;
    other.item_count = 0;
}

//оператор перемещения
template<typename K, typename V>
HashMap<K, V>& HashMap<K, V>::operator=(HashMap&& other) noexcept {
    if (this != &other) {
        clear();
        //перемещаем из other
        buckets = std::move(other.buckets);
        bucket_count = other.bucket_count;
        item_count = other.item_count;
        other.bucket_count = 0;
        other.item_count = 0;
    }
    return *this;
}

template<typename K, typename V>
size_t HashMap<K, V>::custom_hash(const String& str) const {
    size_t hash = 5381;
    const char* c_str = str.c_str();
    for (size_t i = 0; i < str.length(); i++) {
        hash = ((hash << 5) + hash) + c_str[i];
    }
    return hash;
}

template<typename K, typename V>
size_t HashMap<K, V>::get_bucket_index(const K& key) const {
    if (bucket_count == 0) return 0;
    return custom_hash(key) % bucket_count;
}

template<typename K, typename V>
void HashMap<K, V>::resize() {
    size_t new_bucket_count = bucket_count * 2;
    if (new_bucket_count == 0) new_bucket_count = 8;//нач размер
    Vector<Node*> new_buckets;
    for (size_t i = 0; i < new_bucket_count; i++) {
        new_buckets.push_back(nullptr);//пустые списки
    }
    for (size_t i = 0; i < bucket_count; i++) {//хеш
        Node* node = buckets[i];
        while (node) {
            Node* next = node->next;
            size_t new_index = custom_hash(node->key) % new_bucket_count;
            node->next = new_buckets[new_index];//узел в начало цепочки нового списка
            new_buckets[new_index] = node;
            node = next;
        }
    }
    
    buckets = new_buckets;
    bucket_count = new_bucket_count;
}

template<typename K, typename V>
HashMap<K, V>::HashMap() : bucket_count(8), item_count(0) {
    for (size_t i = 0; i < bucket_count; i++) {
        buckets.push_back(nullptr);
    }
}

template<typename K, typename V>
HashMap<K, V>::~HashMap() {
    clear();
}

template<typename K, typename V>
void HashMap<K, V>::put(const K& key, const V& value) {
    if (bucket_count == 0 || (double)item_count / bucket_count > load_factor) {
        resize();
    }
    
    size_t index = get_bucket_index(key);
    Node* node = buckets[index];
    
    while (node) {
        if (node->key == key) {
            node->value = value;
            return;
        }
        node = node->next;
    }
    
    Node* new_node = new Node(key, value);
    new_node->next = buckets[index];
    buckets[index] = new_node;
    item_count++;
}

template<typename K, typename V>
bool HashMap<K, V>::get(const K& key, V& value) const {
    if (bucket_count == 0) return false;
    
    size_t index = get_bucket_index(key);
    Node* node = buckets[index];
    
    while (node) {
        if (node->key == key) {
            value = node->value;
            return true;
        }
        node = node->next;
    }
    return false;
}

template<typename K, typename V>
bool HashMap<K, V>::remove(const K& key) {
    if (bucket_count == 0) return false;
    
    size_t index = get_bucket_index(key);
    Node* node = buckets[index];
    Node* prev = nullptr;
    
    while (node) {
        if (node->key == key) {
            if (prev) {//середина или конец
                prev->next = node->next;
            } else {//начало
                buckets[index] = node->next;
            }
            delete node;
            item_count--;
            return true;
        }
        prev = node;
        node = node->next;
    }
    return false;
}

template<typename K, typename V>
Vector<pair<K, V>> HashMap<K, V>::items() const {
    Vector<pair<K, V>> result;
    for (size_t i = 0; i < bucket_count; i++) {
        Node* node = buckets[i];
        while (node) {
            result.push_back(make_pair(node->key, node->value));
            node = node->next;
        }
    }
    return result;
}

template<typename K, typename V>
size_t HashMap<K, V>::size() const {
    return item_count;
}

template<typename K, typename V>
void HashMap<K, V>::clear() {
    for (size_t i = 0; i < bucket_count; i++) {
        Node* node = buckets[i];
        while (node) {
            Node* next = node->next;
            delete node;
            node = next;
        }
        buckets[i] = nullptr;
    }
    item_count = 0;
}

template<typename K, typename V>
bool HashMap<K, V>::contains(const K& key) const {
    V value;
    return get(key, value);
}

#endif
