#ifndef LOADER_H
#define LOADER_H
#include <fstream>
#include <sstream>
#include "item.h"

// Reads one CSV line into an item. Returns false at end of file.
inline bool readItem(ifstream& file, Item& item) {
    string line, idText;
    while (getline(file, line)) {
        stringstream row(line);
        getline(row, idText, ',');
        getline(row, item.name, ',');
        getline(row, item.category, ',');
        getline(row, item.location, ',');
        getline(row, item.date, ',');
        getline(row, item.status, ',');
        getline(row, item.description);
        stringstream number(idText);
        if (number >> item.id && item.id > 0 && !item.description.empty()) return true;
        // header or bad line: skip it
    }
    return false;
}
#endif
