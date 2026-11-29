#ifndef HASHMAP_H
#define HASHMAP_H
#include "dll.h"

class HashMap {
    struct Node {
        int key;
        DoublyList::Node* dllNode;
        Node* next;
        Node(int k, DoublyList::Node* d, Node* n);
    };
    int size;
    Node** buckets;
    
    static bool isPrime(int n);
    static int nextPrime(int n);
    unsigned int hash(int k) const;
public:
    HashMap(int s);
    ~HashMap();
    HashMap(const HashMap& other) = delete;
    HashMap& operator=(const HashMap& other) = delete;
    DoublyList::Node* find(int k) const;
    void insert(int k, DoublyList::Node* p);
    void remove(int k);
};

#endif