#include <iostream>
#include <climits>
#include <stdexcept>
#include "lruCache.h"

int LRUCache::validateCapacity(int c) {
    if(c<=0) {
        throw std::invalid_argument("Error: Cache Capacity cant be less than or equal to zero");
    }
    return c;
}

LRUCache::LRUCache(int c): capacity(validateCapacity(c)), currentCapacity(0), hits(0), misses(0), evictions(0), totalPuts(0), totalGets(0), map((c*3)/2) {}

bool LRUCache::full() const {
    return currentCapacity==capacity;
}

int LRUCache::getCapacity() const {
    return capacity;
}

void LRUCache::put(int k, int d) {
    totalPuts++;
    DoublyList::Node* temp=map.find(k);
    if(temp!=nullptr) {
        temp->data=d;
        list.moveBack(temp);
    }
    else {
        if(full()) {
            evictions++;
            map.remove(list.getHead()->key);
            list.removeFront();
            currentCapacity--;
        }
        DoublyList::Node* newNode=list.append(d,k);
        map.insert(k,newNode);
        currentCapacity++;
    }
}

int LRUCache::get(int k) {
    totalGets++;
    DoublyList::Node* temp=map.find(k);
    if(temp==nullptr) {
        misses++;
        return INT_MIN;
    }
    hits++;
    list.moveBack(temp);
    return temp->data;
}

void LRUCache::displayStats() const {
    double hitRatio= (hits==0 && misses==0)? 0.0 : double(hits)/(hits+misses);
    std::cout << "-----CACHE STATS-----\nTotal Hits: " << hits << "\nTotal Misses: " << misses << "\nTotal Evictions: " << evictions << "\nHit Ratio: " << hitRatio << "\t Percentage: " << hitRatio * 100 << "\nTotal PUT requests: " << totalPuts << "\nTotal GET requests: " << totalGets << "\n----------------";
}

void LRUCache::displayData() const {
    const DoublyList::Node* temp=list.getHead();
    if(temp==nullptr) {
        std::cout << "Cache Empty\n";
        return ;
    }
    std::cout << "----CACHE DATA(LRU to MRU order and Key,Value Pair)----\n";
    while(temp!=nullptr) {
        std::cout << "(" << temp->key << "," << temp->data << ")\n";
        temp=temp->next;
    }
    std::cout << "\n";
}