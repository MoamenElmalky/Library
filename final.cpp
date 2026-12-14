/*
    Project name: Library;

    project description: This project is a simple library management system that
   allows users to add, delete, search, and print books in the library. It also
   provides statistics about the number of books and total copies available in
   the library. The project uses a linked list to store the books and a queue to
   manage borrow requests;

    Team number : 15;

    Team members:
        1) مازن محمد السيد علي - 252000302
        2) محمد طارق محمد جاد علي - 252001067
        3) حسام نبيل دياب فاوي - 252000108
        4) مؤمن محمد عبدالعزيز السيد - 252000298
        5) محمد ابراهيم محمد عكاشه  - 252000314

    
 */

#include <iostream>
#include <string>

using namespace std;


// book linked lists node class 
class BookNode { 
public:
  int bookNo;
  string title;
  int copies;
  BookNode *next;

  BookNode(int no, string t, int c) {
    bookNo = no;
    title = t;
    copies = c;
    next = nullptr;
  }
};

class BookList { 
private:
  BookNode *head;

  // function to find the book with this number and return the node pointer to it, if not found return nullptr
  BookNode *findNode(int no) {
    BookNode *current = head;
    while (current != nullptr) {
      if (current->bookNo == no) {
        return current;
      }
      current = current->next;
    }
    return nullptr;
  }

  // function to print the information of the book
  void printBook(BookNode *node) {
    cout << "Book No: " << node->bookNo << endl;
    cout << "Title: " << node->title << endl;
    cout << "Copies: " << node->copies << endl;
    // cout << "------------------------" << endl;
  }

public:
  BookList() { head = nullptr; }

  ~BookList() {
    while (head != nullptr) {
      BookNode *temp = head;
      head = head->next;
      delete temp;
    }
  }

  bool isEmpty() { return head == nullptr; }

  bool exists(int no) { return findNode(no) != nullptr; }


  // adding book to the libirary
  void addBook(int no, string title, int copies) {
    // checking if the book already exists
    if (exists(no)) {
      cout << "Error: Book number " << no << " already exists" << endl;
      return;
    }
    // checking if the number of the copies is valid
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
  
  // function to check if we can borrow this book or no
  bool BorrowBook(int no, int qty) {
    BookNode *current = findNode(no);
    if (current == nullptr || current->copies < qty || qty <= 0)
      return false;
    current->copies -= qty;
    return true;
  }

  // function to delete  the book from the library  
  void deleteBook(int no) {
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

  // function to search if the book exists and if yes it prints it
  void searchBook(int no) {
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

  bool printBookByNumber(int no) {
    BookNode *node = findNode(no);
    if (node == nullptr) {
      return false;
    }
    printBook(node);
    return true;
  }

  void printList() {
    if (isEmpty()) {
      cout << "The library is empty" << endl;
      return;
    }
    int cnt = 0;
    BookNode *current = head;
    while (current != nullptr) {
      printBook(current);
      cnt++;
      current = current->next;
    }
    cout << cnt << endl;
  }

  void showStatistics() {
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
};

class QueueNode { 
public:
  int requestId;
  int info;
  int quantity;
  QueueNode *next;

  QueueNode(int reqId, int value, int qnt) {
    requestId = reqId;
    info = value;
    quantity = qnt;
    next = nullptr;
  }
};

class borrowRequestsLinkedQueue {
private:
  QueueNode *front;
  QueueNode *rear;
  int nextRequestId;

public:
  // constructor
  borrowRequestsLinkedQueue() {
    front = nullptr;
    rear = nullptr;
    nextRequestId = 1;
  }

  // destructor
  ~borrowRequestsLinkedQueue() {
    while (!isEmpty()) {
      dequeue();
    }
  }

  // isEmpty
  bool isEmpty() { return front == nullptr; }

  // enqueue
  void enqueue(int value, int qnt) {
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
  int dequeue() {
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
  int getFront() {
    if (isEmpty()) {
      cout << "The borrow queue is empty" << endl;
      return -1;
    } else {
      return front->info;
    }
  } // Moamen Added this to see the front quantity
  // getFrontQuantity
  int getFrontQuantity() {
    if (isEmpty()) {
      return -1;
    } else {
      return front->quantity;
    }
  }
  // getFrontRequestId
  int getFrontRequestId() {
    if (isEmpty()) {
      return -1;
    } else {
      return front->requestId;
    }
  }

  // print
  void print() {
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
};

void showMenu() {
  cout << "Library Management System Menu:" << endl;
  cout << "1. Add book" << endl;
  cout << "2. Delete book" << endl;
  cout << "3. Search book" << endl;
  cout << "4. Print all books" << endl;
  cout << "5. Show statistics" << endl;
  cout << "6. Request borrow" << endl;
  cout << "7. Process current borrow request" << endl;
  cout << "8. Show Borrow Queue" << endl;
  cout << "0. Exit" << endl;
}

int main() { 

  borrowRequestsLinkedQueue borrowQueue;
  BookList bookList;

  string choise;
  do {
    cout << endl;
    showMenu();
    cout << "Enter your choice: ";
    cin >> choise;
    if (choise == "1") {
      int no, copies;
      string title;
      cout << "Enter book number: ";
      cin >> no;
      cout << "Enter book title: ";
      cin.ignore();
      getline(cin, title);
      cout << "Enter number of copies: ";
      cin >> copies;
      bookList.addBook(no, title, copies);
    } else if (choise == "2") {
      int no;
      cout << "Enter book number to delete: ";
      cin >> no;
      bookList.deleteBook(no);
    } else if (choise == "3") {
      int no;
      cout << "Enter book number to search: ";
      cin >> no;
      bookList.searchBook(no);
    } else if (choise == "4") {
      bookList.printList();
    } else if (choise == "5") {
      bookList.showStatistics();
    } else if (choise == "6") {
      int count;
      cout << "How many different books do you want to borrow? ";
      cin >> count;
      if (count <= 0) {
        cout << "Error: Number of books must be greater than zero." << endl;
      } else { // moamen added the for loop to accept distinct copies
        for (int i = 1; i <= count; i++) {
          // Moamen added qty here to accept quantity
          int no, qty;
          cout << "Book #" << i << " - ";
          cout << "Enter book number to request borrow: ";
          cin >> no;
          // moamen added if conditions to accept quantity
          if (bookList.exists(no)) {
            cout << "Enter number of copies to borrow: ";
            cin >> qty;
            if (qty > 0) {
              borrowQueue.enqueue(no, qty);
            } else {
              cout << "Error: Copies must be greater than zero." << endl;
            }
          } else {
            cout << "Book number " << no << " does not exist in the library."
                 << endl;
          }
        }
      }
    } else if (choise == "7") {
      if (borrowQueue.isEmpty()) {
        cout << "No borrow requests to process." << endl;
      } else {
        // moamen added the while loop to process all the copies
        while (!borrowQueue.isEmpty()) {
          int reqId = borrowQueue.getFrontRequestId();
          // Moamen added qty here also to accecpt quantity
          int qty = borrowQueue.getFrontQuantity();
          int bookNo = borrowQueue.dequeue();
          // Moamen changed exists to BorrowBook and added a new argument to
          // accept copies
          if (bookList.BorrowBook(bookNo, qty)) {
            cout << "Request #" << reqId << " -> ACCEPTED! (borrowed " << qty
                 << " copies)" << endl;
            bookList.printBookByNumber(bookNo);
          } else {
            // Moamen changed " is no longer in the library)" to "is unavailable
            // or insufficient copies)"
            cout << "Request #" << reqId << " -> REJECTED! (Book No " << bookNo
                 << " is unavailable or insufficient copies)" << endl;
          }
        }
      }
    } else if (choise == "8") {
      borrowQueue.print();
    } else if (choise == "0") {
      cout << "Exiting the program." << endl;
    } else {
      cout << "Invalid choice. Please try again." << endl;
    }
    cout << "---------------------------------------";
  } while (choise != "0");

  return 0;
}
