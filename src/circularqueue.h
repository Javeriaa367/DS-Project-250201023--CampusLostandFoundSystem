#ifndef CIRCULARQUEUE_H
#define CIRCULARQUEUE_H
#include <iostream>
#include <string>
using namespace std;

const int MAX_CLAIMS = 100;

struct Claim {
    int itemId;
    string claimant;
};

// First claim in is the first one processed
class ClaimQueue {
public:
    Claim claims[MAX_CLAIMS];
    int front, count;
    ClaimQueue() { front = 0; count = 0; }

    bool enqueue(const Claim& claim) {
        if (count == MAX_CLAIMS) return false;
        int rear = (front + count) % MAX_CLAIMS;   // wraps to 0 at the end
        claims[rear] = claim;
        count++;
        return true;
    }
    bool dequeue(Claim& claim) {
        if (count == 0) return false;
        claim = claims[front];
        front = (front + 1) % MAX_CLAIMS;
        count--;
        return true;
    }
    void display() {
        if (count == 0) cout << "No pending claims.\n";
        for (int i = 0; i < count; i++) {
            Claim c = claims[(front + i) % MAX_CLAIMS];
            cout << "Item " << c.itemId << " claimed by " << c.claimant << endl;
        }
    }
};
#endif
