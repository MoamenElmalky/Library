#pragma once
#include "QueueNode.h"
class borrowRequestsLinkedQueue { // -> moamen elmalky and 3okasha
private:
  QueueNode *front;
  QueueNode *rear;
  int nextRequestId;

public:
  // constructor
  borrowRequestsLinkedQueue();
  // destructor
  ~borrowRequestsLinkedQueue();
  // isEmpty
  bool isEmpty();
  // enqueue
  void enqueue(int value, int qnt);
  // dequeue
  int dequeue();
  // getFront
  int getFront();
  // getFrontQuantity
  int getFrontQuantity();
  // getFrontRequestId
  int getFrontRequestId();
  // print
  void print();
};
