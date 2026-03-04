#include "MissionStack.h"
#include <new>     // for std::nothrow

MissionStack::MissionStack()
    : data(nullptr),
      capacity(0),
      top(-1) {
    resize(4);
}

MissionStack::MissionStack(int initialCapacity)
    : data(nullptr),
      capacity(0),
      top(-1) {
    if (initialCapacity < 1) {
        initialCapacity = 4;
    }
    resize(initialCapacity);
}

MissionStack::~MissionStack() {
    delete[] data;
}

bool MissionStack::isEmpty() const {
    return top == -1;
}

int MissionStack::size() const {
    return top + 1;
}

bool MissionStack::push(const Request& req) {
    //Implement push function as explained in the PDF.
    if (size() == 0) {
        top = 0;
        data[top] = req;
        return true;
    }
    if (size() == capacity) {
        resize(capacity * 2);
    }
    top += 1;
    data[top] = req;
    return true;
}

bool MissionStack::pop(Request& outReq) {
    //Implement pop function as explained in the PDF.
    if (top == -1) {
        return false;
    }
    outReq = data[top];
    top -= 1;
    return true;
}

bool MissionStack::peek(Request& outReq) const {
    //Implement peek function as explained in the PDF.
    if (top == -1) {
        return false;
    }
    outReq = data[top];
    return true;
}

void MissionStack::clear() {

    if (top == -1) {
        return;
    }
    top = -1;
}

bool MissionStack::resize(int newCapacity) {
    //Implement resize function as explained in the PDF.
    Request* newData = new Request[newCapacity];
    int current = 0;
    for (int i = 0; i < size(); i++) {
        newData[i] = data[current];
        current = current + 1;
    }
    delete[] data;
    data = newData;

    capacity = newCapacity;
    top = size() - 1;
    return true;

}
