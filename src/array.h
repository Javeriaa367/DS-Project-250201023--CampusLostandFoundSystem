#ifndef ARRAY_H
#define ARRAY_H
#include "item.h"

// Array kept sorted by ID, searched with binary search
class SortedArray {
public:
    Item* data;
    int size, capacity;

    SortedArray(int cap) {
        capacity = cap;
        size = 0;
        data = new Item[capacity];
    }
    ~SortedArray() { delete[] data; }

    // First position whose ID is >= the wanted ID
    int position(int id) {
        int low = 0, high = size;
        while (low < high) {
            int mid = (low + high) / 2;
            if (data[mid].id < id) low = mid + 1;
            else high = mid;
        }
        return low;
    }
    Item* find(int id) {
        int p = position(id);
        if (p < size && data[p].id == id) return &data[p];
        return NULL;
    }
    bool insert(const Item& item) {
        if (size == capacity || find(item.id) != NULL) return false;
        int p = position(item.id);
        for (int i = size; i > p; i--) data[i] = data[i - 1];   // make a gap
        data[p] = item;
        size++;
        return true;
    }
    bool remove(int id) {
        if (find(id) == NULL) return false;
        for (int i = position(id); i < size - 1; i++) data[i] = data[i + 1];  // close gap
        size--;
        return true;
    }
    int countName(const string& name, bool show) {
        int count = 0;
        for (int i = 0; i < size; i++) {
            if (data[i].name == name) {
                count++;
                if (show) printItem(data[i]);
            }
        }
        return count;
    }
};
#endif
