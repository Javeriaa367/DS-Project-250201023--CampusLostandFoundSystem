#include <limits>
#include "array.h"
#include "hashtable.h"
#include "circularqueue.h"
#include "loader.h"

// Keeps asking until a positive number is typed
int readNumber(const string& message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value > 0) break;
        if (cin.eof()) exit(0);
        cout << "Enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

string readText(const string& message) {
    string text;
    do {
        cout << message;
        if (!getline(cin, text)) exit(0);
    } while (text.empty());
    return text;
}

int main() {
    SortedArray arr(120000);
    LinkedList list;
    HashTable hashTable;
    ClaimQueue claims;
    Item item;

    ifstream file("datasets/items_50000.csv");
    if (!file) cout << "Dataset not found. Starting empty.\n";
    while (file && readItem(file, item)) {
        if (arr.insert(item)) {        // false for duplicate ID or full array
            list.insert(item);
            hashTable.insert(item);
        }
    }
    cout << "Loaded records: " << arr.size << endl;

    while (true) {
        cout << "\n===== CAMPUS LOST AND FOUND =====\n"
             << "1. Add Lost Item\n2. Add Found Item\n3. Search by ID\n4. Search by Name\n"
             << "5. Display All Items\n6. Delete Item\n7. Submit Claim\n8. Process Claim\n"
             << "9. Pending Claims\n10. Statistics\n11. Benchmark Help\n12. Exit\n";
        int choice = readNumber("Enter your choice: ");

        if (choice == 1 || choice == 2) {
            item.id = readNumber("ID: ");
            if (arr.find(item.id) != NULL) {
                cout << "This ID already exists.\n";
                continue;
            }
            if (arr.size == arr.capacity) {
                cout << "Storage is full.\n";
                continue;
            }
            item.name = readText("Name: ");
            item.category = readText("Category: ");
            item.location = readText("Location: ");
            item.date = readText("Date: ");
            item.description = readText("Description: ");
            item.status = (choice == 1) ? "Lost" : "Found";
            arr.insert(item);
            list.insert(item);
            hashTable.insert(item);
            cout << "Item added.\n";
        } else if (choice == 3) {
            Item* found = hashTable.find(readNumber("ID: "));
            if (found == NULL) cout << "Item not found.\n";
            else printItem(*found);
        } else if (choice == 4) {
            if (arr.countName(readText("Name: "), true) == 0) cout << "No match.\n";
        } else if (choice == 5) {
            if (arr.size == 0) cout << "No records.\n";
            for (int i = 0; i < arr.size; i++) printItem(arr.data[i]);
        } else if (choice == 6) {
            int id = readNumber("ID: ");
            if (arr.remove(id)) {
                list.remove(id);
                hashTable.remove(id);
                cout << "Deleted.\n";
            } else cout << "Item not found.\n";
        } else if (choice == 7) {
            Claim c;
            c.itemId = readNumber("Item ID: ");
            if (arr.find(c.itemId) == NULL) {
                cout << "Item not found.\n";
                continue;
            }
            c.claimant = readText("Your name: ");
            if (claims.enqueue(c)) cout << "Claim submitted.\n";
            else cout << "Claim queue is full.\n";
        } else if (choice == 8) {
            Claim c;
            if (!claims.dequeue(c)) cout << "No pending claims.\n";
            else if (arr.find(c.itemId) == NULL) cout << "Item was deleted. Claim removed.\n";
            else cout << "Processed claim by " << c.claimant << " for item " << c.itemId << endl;
        } else if (choice == 9) {
            claims.display();
        } else if (choice == 10) {
            int lost = 0;
            for (int i = 0; i < arr.size; i++)
                if (arr.data[i].status == "Lost") lost++;
            cout << "Total: " << arr.size << "  Lost: " << lost
                 << "  Found: " << arr.size - lost << endl;
        } else if (choice == 11) {
            cout << "Exit, then run: benchmark <1=array 2=list 3=hash> <size>\n";
        } else if (choice == 12) {
            break;
        } else cout << "Invalid choice.\n";
    }
    return 0;
}
