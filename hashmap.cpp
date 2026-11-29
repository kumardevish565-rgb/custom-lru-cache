#include "hashmap.h"

HashMap::Node::Node(int k, DoublyList::Node* d, Node* n): key(k), dllNode(d), next(n) {}

bool HashMap::isPrime(int n) {
    if(n<=1) {
        return false;
    }
    if(n<=3) {
        return true;
    }
    for(long long int a=2;a*a<=n;a++) {
        if(n%a==0) {
            return false;
        }
    }
    return true;
}

int HashMap::nextPrime(int n) {
    if(n<=7) {
        return 7;
    }
    if(n%2==0) {
        n++;
    }
    while(!isPrime(n)) {
        n+=2;
    }
    return n;
}

unsigned int HashMap::hash(int k) const {
    unsigned int z=static_cast<unsigned int>(k);
    z^= z >> 16;
    z*= 1123;
    z^= z >> 8;
    z*= 0x7b1f3;
    z^= z >> 3;
    return z % size; 
}

HashMap::HashMap(int s): size(nextPrime(s)), buckets(new Node*[size]{}) {}

HashMap::~HashMap() {
    for(int a=0;a<size;a++) {
        Node* curr=buckets[a];
        while(curr!=nullptr) {
            Node* temp=curr->next;
            delete curr;
            curr=temp;
        }
    }
    delete[] buckets;
}

DoublyList::Node* HashMap::find(int k) const {
    unsigned int idx=hash(k);
    const Node* temp=buckets[idx];
    while(temp!=nullptr) {
        if(temp->key==k) {
            return temp->dllNode;
        }
        temp=temp->next;
    }
    return nullptr;
}

void HashMap::insert(int k, DoublyList::Node* p) {
    unsigned int idx=hash(k);
    Node* temp=new Node(k,p,buckets[idx]);
    buckets[idx]=temp;
}

void HashMap::remove(int k) {
    unsigned int idx=hash(k);
    if(buckets[idx]==nullptr) {
        return ;
    }
    Node* curr=buckets[idx];   
    Node* prev=nullptr;
    while(curr!=nullptr && curr->key!=k) {
        prev=curr;
        curr=curr->next;
    }
    if(curr==nullptr) {
        return ;
    }
    if(prev==nullptr) {
        buckets[idx]=curr->next;
    }
    else {
        prev->next=curr->next;
    }
    delete curr;
}