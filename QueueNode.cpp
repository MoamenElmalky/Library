#include "QueueNode.h"
QueueNode::QueueNode(int reqId, int value, int qnt) {
  requestId = reqId;
  info = value;
  quantity = qnt;
  next = nullptr;
}
