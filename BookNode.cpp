#include "BookNode.h"

BookNode::BookNode(int no, string t, int c) {
  bookNo = no;
  title = t;
  copies = c;
  next = nullptr;
}
