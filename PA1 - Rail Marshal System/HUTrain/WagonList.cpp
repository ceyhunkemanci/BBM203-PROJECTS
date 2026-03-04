#include "WagonList.h"

#include <iostream>

WagonList::~WagonList() { clear(); }

void WagonList::clear()
{
    // TODO: Delete all Wagon objects in this list and reset pointers.
    if (front == nullptr) return;
    while (front != nullptr) {
        Wagon *temp = front;
        front = front->getNext();
        delete temp;
    }
    rear = nullptr;
    totalWeight = 0;


}

WagonList::WagonList(WagonList &&other) noexcept
{
    front = other.front;
    rear = other.rear;
    totalWeight = other.totalWeight;
    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;

    // TODO: Implement move constructor.
    // Transfer ownership of 'other' list’s nodes into this list
    // and leave 'other' in an empty but valid state.
}

WagonList &WagonList::operator=(WagonList &&other) noexcept
{   // Operation version of the move constructor.
    // TODO: Implement it.
    if (this == &other) return *this ;
    clear();
    front = other.front;
    rear = other.rear;
    totalWeight = other.totalWeight;
    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
    return *this;
}

Wagon *WagonList::findById(int id)
{
    // TODO: Find and return the Wagon with given ID.
    // Return nullptr if not found.
    if (front == nullptr) return nullptr ;
    Wagon *tmp = front;
    while (tmp != nullptr){
        if (id == tmp->getID()) {
            return tmp ;
        }
        tmp = tmp->getNext();
    }
    return nullptr;
}

void WagonList::addWagonToRear(Wagon *w)
{
    // TODO: Add a Wagon to the rear (end) of the list.
    // This function does not respect the weight order
    // it inserts to end regardless of the weight
    if (w == nullptr) return;
    totalWeight += w->getWeight();
    w->setNext(nullptr);
    if (front == nullptr) {
        w->setPrev(nullptr);
        front = w;
        rear = w;
    }
    else {

        w->setPrev(rear);
        rear->setNext(w);
        rear = w;
    }
}

int WagonList::getTotalWeight() const { return totalWeight; }

bool WagonList::isEmpty() const
{
    // TODO: Return true if the list has no wagons.
    if (front == nullptr) return true;
    return false;
}

void WagonList::insertSorted(Wagon *wagon)
{
    // TODO: Insert wagon into this list in descending order of weight.
    if (wagon == nullptr) return;
    if (front == nullptr) {
        front = wagon;
        rear = wagon;
        wagon->setPrev(nullptr);
        wagon->setNext(nullptr);
        totalWeight += wagon->getWeight();
        return;
    }
    int weight = wagon->getWeight();
    if (weight >= front->getWeight()) {
        wagon->setNext(front);
        wagon->setPrev(nullptr);
        front->setPrev(wagon);
        front = wagon;
        totalWeight += wagon->getWeight();
        return;
    }
    if (weight <= rear->getWeight()) {
        rear->setNext(wagon);
        wagon->setPrev(rear);
        wagon->setNext(nullptr);
        rear = wagon;
        totalWeight += wagon->getWeight();
        return;
    }
    for ( Wagon *temp = front->getNext(); temp != nullptr; temp = temp->getNext() ) {
        if (weight >= temp->getWeight()) {
            Wagon* prev = temp->getPrev();
            wagon->setNext(temp);
            wagon->setPrev(prev);
            prev->setNext(wagon);
            temp->setPrev(wagon);
            totalWeight += wagon->getWeight();
            break;
        }
    }

}

void WagonList::appendList(WagonList &&other)
{
   // TODO: Append another WagonList to this one (merge them).
   // Use move semantics to avoid deep copies. (Double && at the parameter already makes it so)
   // 'other' should end up empty after this operation
   // At merge lists (blocks) will be protected 
   // But the one with heavier wagon at the front will be before the other list
    if (other.front == nullptr) return;
    if (front == nullptr) {
        front = other.front;
        rear = other.rear;
        totalWeight = other.totalWeight;
        other.front = nullptr;
        other.rear = nullptr;
        other.totalWeight = 0;
        return;
    }
    rear->setNext(other.front);
    other.front->setPrev(rear);
    rear = other.rear;
    totalWeight += other.getTotalWeight();
    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
}

Wagon *WagonList::detachById(int id)
{
    // TODO: Remove a specific wagon (by ID) from this list and return it.
    // Use: std::cout << "Wagon " << toRemove->id << " detached from Wagon List. " << std::endl;
    // Return nullptr if wagon not found.
    if (front == nullptr) return nullptr ;
    Wagon *tmp = front;
    while (tmp != nullptr){
        if (id == tmp->getID()) {
            Wagon* prev = tmp->getPrev();
            Wagon* next = tmp->getNext();
            if (prev != nullptr)
                prev->setNext(next);
            else
                front = next;

            if (next != nullptr)
                next->setPrev(prev);
            else
                rear = prev;
            tmp->setPrev(nullptr);
            tmp->setNext(nullptr);
            totalWeight -= tmp->getWeight();
            return tmp ;
        }
        tmp = tmp->getNext();
    }
    return nullptr;
}


WagonList WagonList::splitAtById(int id)
{
    WagonList newList; // return-by-value (will be moved automatically)

    // TODO: Split this list into two lists at the wagon with given ID.
    // The wagon with 'id' becomes the start of the new list.
    // Return the new WagonList (move return).
    // If 'id' not found, return an empty list.
    Wagon *tmp = front;
    int tempTotalWeight = 0;
    while (tmp != nullptr) {
        Wagon *prev = tmp->getPrev();
        if (prev != nullptr) tempTotalWeight += prev->getWeight();
        if (id == tmp->getID()) {
            if (tmp == front) {
                newList.front = tmp;
                newList.rear = rear;
                newList.totalWeight = totalWeight;
                front = nullptr;
                rear = nullptr;
                totalWeight = 0;
            }
            else if (tmp == rear) {
                newList.front = tmp;
                newList.rear = tmp;
                tmp->setPrev(nullptr);
                rear = prev;
                rear->setNext(nullptr);
                newList.totalWeight = tmp->getWeight();
                totalWeight -= tmp->getWeight();
            }
            else {
                newList.front = tmp;
                tmp->setPrev(nullptr);
                newList.rear = rear;
                newList.totalWeight = totalWeight- tempTotalWeight;
                totalWeight = tempTotalWeight;
                rear = prev;
                rear->setNext(nullptr);
            }
            break;
        }
        tmp = tmp->getNext();
    }
    return newList;

}

// Print is already implemented
void WagonList::print() const
{

    std::cout << *this << std::endl;
    return;
}

// << operator is already implemented
std::ostream &operator<<(std::ostream &os, const WagonList &list)
{
    if (list.isEmpty())
        return os;

    Wagon *current = list.front;

    while (current)
    {
        os << "W" << current->getID() << "(" << current->getWeight() << "ton)";
        if (current->getNext())
            os << " - ";
        current = current->getNext();
    }
    return os;
}
