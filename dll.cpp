#include "dll.h"

DoublyList::Node::Node(int d, int k, Node* p, Node* n): data(d), key(k), prev(p), next(n) {}

DoublyList::DoublyList(): head(nullptr), tail(nullptr) {}

DoublyList::~DoublyList() {
    while(head!=nullptr) {
        Node* temp=head->next;
        delete head;
        head=temp;
    }
}

DoublyList::Node* DoublyList::append(int value, int k) {
    Node* temp=new Node(value,k,tail,nullptr);
    if(tail==nullptr) {
        head=tail=temp;
    }
    else {
        tail->next=temp;
        tail=temp;
    }
    return temp;
}

void DoublyList::removeFront() {
    if(head==nullptr) {
        return ;
    }
    Node* temp=head;
    if(head==tail) {
        head=tail=nullptr;
    }
    else {
        head->next->prev=nullptr;
        head=head->next;
    }
    delete temp;
}

void DoublyList::moveBack(Node* ptr) {
    if(ptr==nullptr || tail==nullptr || ptr==tail) {
        return ;
    }
    if(ptr==head) {
        head=head->next;
    }
    else {
        ptr->prev->next=ptr->next;
    }
    ptr->next->prev=ptr->prev;
    tail->next=ptr;
    ptr->prev=tail;
    ptr->next=nullptr;
    tail=tail->next;
}

const DoublyList::Node* DoublyList::getHead() const {
    return head;
}