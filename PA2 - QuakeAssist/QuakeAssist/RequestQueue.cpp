#include "RequestQueue.h"

#include <iostream>
#include <new> // for std::nothrow
#include <ostream>

RequestQueue::RequestQueue()
    : data(nullptr),
      capacity(0),
      front(0),
      rear(0),
      count(0) {
    // start with a small default capacity
    resize(4);
}

RequestQueue::RequestQueue(int initialCapacity)
    : data(nullptr),
      capacity(0),
      front(0),
      rear(0),
      count(0) {
    if (initialCapacity < 1) {
        initialCapacity = 4;
    }
    resize(initialCapacity);
}

RequestQueue::~RequestQueue() {
    delete[] data;
}

bool RequestQueue::isEmpty() const {
    return count == 0;
}

bool RequestQueue::isFull() const {
    return count == capacity;
}

int RequestQueue::size() const {
    return count;
}

int RequestQueue::nextIndex(int idx) const {
    if (capacity == 0) return 0;
    return (idx + 1) % capacity;
}

bool RequestQueue::enqueue(const Request& req) {
    if (isFull()) {
        resize(capacity * 2);
    }
    if (isEmpty()) {
        front = 0;
    }

    rear = nextIndex(rear);
    data[rear] = req;
    count++;
    return true;
}

bool RequestQueue::dequeue(Request& outReq) {
    //Implement dequeue function as explained in the PDF.
    if (isEmpty()) {
        return false;
    }
    outReq = data[front];
    count--;
    if (front == rear) {
        front = rear = -1;
    }
    else {front = nextIndex(front);}


    return true;

}

bool RequestQueue::peek(Request& outReq) const {
    //Implement peek function as explained in the PDF.
    if (isEmpty()) {
        return false;
    }
    outReq = data[front];
    return true;
}

void RequestQueue::clear() {
    front = 0;
    rear = 0;
    count = 0;
}

bool RequestQueue::removeById(const std::string& id) {
    //Implement removeById function as explained in the PDF.
    int found_index = -1;
    if (isEmpty()) {
        return false;
    }
    int currIndex = front;
    for (int i = 0; i < count; i++) {
        if (data[currIndex].getId() == id) {
            found_index = currIndex;
        }
        currIndex = nextIndex(currIndex);
    }
    if (found_index == -1 ) {
        return false;
    }

    int curr = found_index;

    while (curr != rear) {
        int next = nextIndex(curr);
        data[curr] = data[next];
        curr = next;
    }
    rear = (rear - 1 + capacity) % capacity;
    count--;
    if (count == 0) {
        front = 0;
        rear = 0;
    }
    return true;
}

bool RequestQueue::resize(int newCapacity) {
    //Implement resize function as explained in the PDF.
    Request* newData = new Request[newCapacity];
    int current = front;
    for (int i = 0; i < count; i++) {
        newData[i] = data[current];
        current = nextIndex(current);
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
    front = 0;
    rear = count - 1;
    return true;
}