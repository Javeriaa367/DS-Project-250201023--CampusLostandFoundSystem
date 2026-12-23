#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include "item.h"

struct Node {
    Item item;
    Node* next;   // address of the following node
};

class LinkedList {
public:
    Node* head;
    LinkedList() { head = NULL; }
    ~LinkedList() {                 // free every node
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    // Adds at the front. The caller checks for duplicate IDs.
    void insert(const Item& item) {
        Node* node = new Node;
        node->item = item;
        node->next = head;
        head = node;
    }
    Item* find(int id) {
        for (Node* current = head; current != NULL; current = current->next)
            if (current->item.id == id) return &current->item;
        return NULL;
    }
    bool remove(int id) {
        Node* previous = NULL;
        Node* current = head;
        while (current != NULL && current->item.id != id) {
            previous = current;
            current = current->next;
        }
        if (current == NULL) return false;             // not found
        if (previous == NULL) head = current->next;    // removing first node
        else previous->next = current->next;           // skip over the node
        delete current;
        return true;
    }
    int countName(const string& name, bool show) {
        int count = 0;
        for (Node* current = head; current != NULL; current = current->next) {
            if (current->item.name == name) {
                count++;
                if (show) printItem(current->item);
            }
        }
        return count;
    }
};
#endif
