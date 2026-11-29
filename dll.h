#ifndef DLL_H
#define DLL_H

class DoublyList {
public:
    struct Node {
        int data;
        int key;
        Node* prev;
        Node* next;
        Node(int d, int k, Node* p, Node* n);
    };
    DoublyList();
    ~DoublyList();
    DoublyList(const DoublyList& other) = delete;
    DoublyList& operator=(const DoublyList& other) = delete;
    Node* append(int value,int k);
    void removeFront();
    void moveBack(Node* ptr);
    const Node* getHead() const;
private:
    Node* head;
    Node* tail;
};

#endif