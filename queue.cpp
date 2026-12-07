// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name:
// CruzID:
//
// Implement every function declared in queue.h: a queue stored in a circular
// buffer (Section 3). You may add your own helper functions, but mark them static.
#include "queue.h"

// ---------------------------------------------------------------------------
// The queue (Section 3)
// ---------------------------------------------------------------------------

// Make the buffer bigger: capacity 8 if empty, otherwise double. Copy the values
// in queue order (front first) to indices 0, 1, ..., and set front to 0.
static void grow(Queue& q) {
    int oldCap = (int)q.data.size();
    int newCap = (oldCap == 0) ? 8 : oldCap * 2;

    std::vector<int> bigger(newCap);
    for (int i = 0; i < q.count; i++) {
        bigger[i] = q.data[(q.front + i) % oldCap];
    }
    q.data.swap(bigger);
    q.front = 0;
}

void enqueue(Queue& q, int value) {
    if (q.count == (int)q.data.size()) {
        grow(q);
    }
    int back = (q.front + q.count) % (int)q.data.size();
    q.data[back] = value;
    q.count++;
}

int dequeue(Queue& q) {
    int value = q.data[q.front];
    q.front = (q.front + 1) % (int)q.data.size();
    q.count--;
    return value;
}

bool isEmpty(const Queue& q) {
    return q.count == 0;
}

void clearQueue(Queue& q) {
    q.front = 0;
    q.count = 0;
}