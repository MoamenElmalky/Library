#include "BookList.h"
using namespace std;
// -> tarek and hossam
BookNode *BookList::findNode(int no) {
  BookNode *current = head;
  while (current != nullptr) {
    if (current->bookNo == no) {
      return current;
    }
    current = current->next;
  }
  return nullptr;
}

void BookList::printBook(BookNode *node) {
  cout << "Book No: " << node->bookNo << endl;
  cout << "Title: " << node->title << endl;
  cout << "Copies: " << node->copies << endl;
  cout << "------------------------" << endl;
}

BookList::BookList() { head = nullptr; }

BookList::~BookList() {
  while (head != nullptr) {
    BookNode *temp = head;
    head = head->next;
    delete temp;
  }
}

bool BookList::isEmpty() { return head == nullptr; }

bool BookList::exists(int no) { return findNode(no) != nullptr; }

void BookList::addBook(int no, string title, int copies) {
  if (exists(no)) {
    cout << "Error: Book number " << no << " already exists" << endl;
    return;
  }
  if (copies <= 0) {
    cout << "Error: Copies cannot be negative or zero" << endl;
    return;
  }
  BookNode *newNode = new BookNode(no, title, copies);
  if (isEmpty()) {
    head = newNode;
  } else {
    BookNode *current = head;
    while (current->next != nullptr) {
      current = current->next;
    }
    current->next = newNode;
  }
  cout << "Book added successfully" << endl;
}
bool BookList::BorrowBook(int no, int qty) {
  BookNode *current = findNode(no);
  if (current == nullptr || current->copies < qty || qty <= 0)
    return false;
  current->copies -= qty;
  return true;
}

void BookList::deleteBook(int no) {
  if (isEmpty()) {
    cout << "The library is empty" << endl;
    return;
  }
  BookNode *temp;
  if (head->bookNo == no) {
    temp = head;
    head = head->next;
    delete temp;
    cout << "Book deleted successfully" << endl;
    return;
  }
  BookNode *current = head;
  while (current->next != nullptr && current->next->bookNo != no) {
    current = current->next;
  }
  if (current->next == nullptr) {
    cout << "Book not found" << endl;
    return;
  }
  temp = current->next;
  current->next = temp->next;
  delete temp;
  cout << "Book deleted successfully" << endl;
}

void BookList::searchBook(int no) {
  if (isEmpty()) {
    cout << "The library is empty" << endl;
    return;
  }
  BookNode *node = findNode(no);
  if (node == nullptr) {
    cout << "Book not found" << endl;
  } else {
    printBook(node);
  }
}

bool BookList::printBookByNumber(int no) {
  BookNode *node = findNode(no);
  if (node == nullptr) {
    return false;
  }
  printBook(node);
  return true;
}

void BookList::printList() {
  if (isEmpty()) {
    cout << "The library is empty" << endl;
    return;
  }
  BookNode *current = head;
  while (current != nullptr) {
    printBook(current);
    current = current->next;
  }
}

void BookList::showStatistics() {
  int count = 0;
  int totalCopies = 0;
  BookNode *current = head;
  while (current != nullptr) {
    count++;
    totalCopies = totalCopies + current->copies;
    current = current->next;
  }
  cout << "Number of books: " << count << endl;
  cout << "Total copies: " << totalCopies << endl;
}
