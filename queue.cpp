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

void enqueue(Queue& q, int value) {
    // if queue is full then grow buffer
    if (q.count == q.data.size()){
        int newMax;

        if (q.data.empty()){
            newMax = 8;
        } else {
            newMax = q.data.size() * 2;
        }

        std::vector<int> newData(newMax);

        // Copy new elements front to back
        for (int i = 0; i < q.count; i++){
            newData[i] = q.data[(q.front + i) % q.data.size()];
        }

        q.data = newData;
        q.front = 0;
    }

    // position at the back

    int back = (q.front + q.count) % q.data.size();

    q.data[back] = value;
    q.count++;
}

int dequeue(Queue& q) {
    int value = q.data[q.front];

    q.front = (q.front + 1) % q.data.size();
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

