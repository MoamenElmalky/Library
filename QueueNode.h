#pragma once
#include <iostream>
#include <string>
class QueueNode { // -> moamen elmalky
public:
  int requestId;
  int info;
  int quantity;
  QueueNode *next;

  QueueNode(int reqId, int value, int qnt);
};
