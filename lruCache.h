#ifndef LRUCACHE_H
#define LRUCACHE_H
#include "hashmap.h"

class LRUCache {
    const int capacity;
    int currentCapacity;
    int hits;
    int misses;
    int evictions;
    int totalPuts;
    int totalGets;
    DoublyList list;
    HashMap map;

    static int validateCapacity(int c);
public:
    LRUCache(int c);
    LRUCache(const LRUCache& other) = delete;
    LRUCache& operator=(const LRUCache& other) = delete;
    bool full() const;
    int getCapacity() const;
    void put(int k, int d);
    int get(int k);
    void displayData() const;
    void displayStats() const;
};  

#endif