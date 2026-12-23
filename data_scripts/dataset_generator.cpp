#include <fstream>
#include <iostream>
#include <random>
#include <string>
using namespace std;

int main() {
    string names[] = {"Wallet", "Phone", "Laptop", "Calculator", "Keys",
                      "ID Card", "Bottle", "Bag", "Watch", "Notebook"};
    string categories[] = {"Personal", "Electronics", "Electronics", "Electronics", "Personal",
                           "Document", "Personal", "Personal", "Accessory", "Stationery"};
    string places[] = {"Library", "Cafeteria", "CS Lab", "Auditorium", "Parking", "Hostel"};
    string colors[] = {"Black", "Blue", "Red", "White", "Grey"};
    int sizes[] = {10000, 25000, 50000, 100000};
    mt19937 rng(42);   // fixed seed = same data every time

    for (int s = 0; s < 4; s++) {
        string path = "datasets/items_" + to_string(sizes[s]) + ".csv";
        ofstream file(path);
        if (!file) {
            cout << "Cannot create " << path << endl;
            return 1;
        }
        file << "id,name,category,location,date,status,description\n";
        for (int i = 1; i <= sizes[s]; i++) {
            int n = rng() % 10;
            int place = rng() % 6;
            int color = rng() % 5;
            int day = rng() % 28 + 1;
            int month = rng() % 11 + 1;
            string status = (rng() % 2 == 0) ? "Lost" : "Found";
            // even IDs are unique and leave odd IDs free for new records
            file << i * 2 << ',' << names[n] << ',' << categories[n] << ',' << places[place]
                 << ',' << day << '-' << month << "-2026," << status << ','
                 << colors[color] << ' ' << names[n] << '\n';
        }
        cout << "Created " << path << endl;
    }
    return 0;
}
