#ifndef ITEM_H
#define ITEM_H
#include <iostream>
#include <string>
using namespace std;

// One lost or found record
struct Item {
    int id;
    string name, category, location, date, status, description;
};

inline void printItem(const Item& item) {
    cout << item.id << " | " << item.name << " | " << item.category << " | "
         << item.location << " | " << item.date << " | " << item.status
         << " | " << item.description << endl;
}
#endif
