#pragma once
#include "BookNode.h"
class BookList { // -> tarek and hossam
private:
  BookNode *head;

  BookNode *findNode(int no);

  void printBook(BookNode *node);

public:
  BookList();

  ~BookList();

  bool isEmpty();

  bool exists(int no);

  void addBook(int no, string title, int copies);
  bool BorrowBook(int no, int qty);

  void deleteBook(int no);

  void searchBook(int no);

  bool printBookByNumber(int no);

  void printList();

  void showStatistics();
};
