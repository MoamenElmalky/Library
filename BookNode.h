#pragma once
#include <iostream>
#include <string>
using namespace std;
class BookNode { // -> tarek
public:
  int bookNo;
  string title;
  int copies;
  BookNode *next;

  BookNode(int no, string t, int c);
};
