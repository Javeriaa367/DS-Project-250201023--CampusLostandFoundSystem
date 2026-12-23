#include <chrono>
#include <cstdlib>
#include <random>
#include "array.h"
#include "hashtable.h"
#include "loader.h"
#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "psapi.lib")
#else
#include <sys/resource.h>
#endif

// Highest memory used by this program so far, in MB
double peakMemoryMB() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS info;
    GetProcessMemoryInfo(GetCurrentProcess(), &info, sizeof(info));
    return info.PeakWorkingSetSize / (1024.0 * 1024.0);
#else
    rusage info;
    getrusage(RUSAGE_SELF, &info);
    return info.ru_maxrss / 1024.0;
#endif
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Use: benchmark <1=array 2=list 3=hash> <10000|25000|50000|100000>\n";
        return 1;
    }
    int type = atoi(argv[1]);
    int n = atoi(argv[2]);
    ifstream file("datasets/items_" + string(argv[2]) + ".csv");
    if (type < 1 || type > 3 || !file) {
        cout << "Wrong type or dataset missing.\n";
        return 1;
    }

    // Only the chosen structure receives data, so memory is measured fairly
    SortedArray arr(type == 1 ? n + 10000 : 1);
    LinkedList list;
    HashTable* hashTable = NULL;
    if (type == 3) hashTable = new HashTable;

    Item item;
    while (readItem(file, item)) {
        if (type == 1) arr.insert(item);
        else if (type == 2) list.insert(item);
        else hashTable->insert(item);
    }

    mt19937 rng(7);    // same operations for every structure
    long long hits = 0;
    auto start = chrono::steady_clock::now();
    for (int i = 0; i < 10000; i++) {
        int kind = i % 10;                 // 5 search, 1 name, 2 insert, 2 delete
        int id = (rng() % n + 1) * 2;      // an ID from the dataset
        if (kind == 6 || kind == 7) id--;  // odd ID for a new record

        if (kind < 5) {
            Item* found;
            if (type == 1) found = arr.find(id);
            else if (type == 2) found = list.find(id);
            else found = hashTable->find(id);
            if (found != NULL) hits++;
        } else if (kind == 5) {
            if (type == 1) hits += arr.countName("Wallet", false);
            else if (type == 2) hits += list.countName("Wallet", false);
            else hits += hashTable->countName("Wallet", false);
        } else if (kind < 8) {
            item.id = id;
            if (type == 1) arr.insert(item);       // checks duplicates itself
            else if (type == 2) {
                if (list.find(id) == NULL) list.insert(item);
            } else {
                if (hashTable->find(id) == NULL) hashTable->insert(item);
            }
        } else {
            if (type == 1) hits += arr.remove(id);
            else if (type == 2) hits += list.remove(id);
            else hits += hashTable->remove(id);
        }
    }
    auto stop = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(stop - start).count();
    double mb = peakMemoryMB();

    string names[] = {"SortedArray", "LinkedList", "HashTable"};
    ofstream out("benchmarks/results.csv", ios::app);
    out << names[type - 1] << ',' << n << ',' << ms << ',' << mb << ',' << hits << '\n';
    cout << names[type - 1] << " N=" << n << " time=" << ms << " ms, peak=" << mb
         << " MB, hits=" << hits << endl;
    delete hashTable;
    return 0;
}
