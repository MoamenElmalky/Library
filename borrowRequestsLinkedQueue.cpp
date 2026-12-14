#include "borrowRequestsLinkedQueue.h"
using namespace std;
// -> moamen elmalky and 3okasha
// constructor
borrowRequestsLinkedQueue::borrowRequestsLinkedQueue() {
  front = nullptr;
  rear = nullptr;
  nextRequestId = 1;
}

// destructor
borrowRequestsLinkedQueue::~borrowRequestsLinkedQueue() {
  while (!isEmpty()) {
    dequeue();
  }
}

// isEmpty
bool borrowRequestsLinkedQueue::isEmpty() { return front == nullptr; }

// enqueue
void borrowRequestsLinkedQueue::enqueue(int value, int qnt) {
  QueueNode *newNode = new QueueNode(nextRequestId, value, qnt);
  nextRequestId++;
  if (isEmpty()) {
    front = newNode;
    rear = newNode;
  } else {
    rear->next = newNode;
    rear = newNode;
  } // Moamen Changed this here to accept copies
  cout << "Request #" << newNode->requestId << " | Book No: " << newNode->info
       << " | Copies: " << newNode->quantity
       << " -> has been added successfully!" << endl;
}

// dequeue
int borrowRequestsLinkedQueue::dequeue() {
  if (isEmpty()) {
    cout << "The borrow queue is empty" << endl;
    return -1;
  }
  QueueNode *temp = front;
  int value = front->info;
  front = front->next;
  if (front == nullptr) {
    rear = nullptr;
  }
  delete temp;
  return value;
}

// getFront
int borrowRequestsLinkedQueue::getFront() {
  if (isEmpty()) {
    cout << "The borrow queue is empty" << endl;
    return -1;
  } else {
    return front->info;
  }
} // Moamen Added this to see the front quantity
// getFrontQuantity
int borrowRequestsLinkedQueue::getFrontQuantity() {
  if (isEmpty()) {
    return -1;
  } else {
    return front->quantity;
  }
}
// getFrontRequestId
int borrowRequestsLinkedQueue::getFrontRequestId() {
  if (isEmpty()) {
    return -1;
  } else {
    return front->requestId;
  }
}

// print
void borrowRequestsLinkedQueue::print() {
  if (isEmpty()) {
    cout << "The borrow queue is empty" << endl;
  } else {
    QueueNode *current = front;
    while (current != nullptr) {
      cout << "Request #" << current->requestId
           << " | Book No: " << current->info
           << " | Copies: " << current->quantity << endl;
      current = current->next;
    }
  }
}
