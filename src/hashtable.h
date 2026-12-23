#ifndef HASHTABLE_H
#define HASHTABLE_H
#include "linkedlist.h"

const int TABLE_SIZE = 100003;   // prime number of chains

// An array of linked lists (chaining). IDs must be positive.
class HashTable {
public:
    LinkedList* table;
    HashTable() { table = new LinkedList[TABLE_SIZE]; }
    ~HashTable() { delete[] table; }

    int index(int id) { return id % TABLE_SIZE; }
    void insert(const Item& item) { table[index(item.id)].insert(item); }
    Item* find(int id) { return table[index(id)].find(id); }
    bool remove(int id) { return table[index(id)].remove(id); }

    // A name is not the key, so every chain must be checked
    int countName(const string& name, bool show) {
        int count = 0;
        for (int i = 0; i < TABLE_SIZE; i++) count += table[i].countName(name, show);
        return count;
    }
};
#endif
