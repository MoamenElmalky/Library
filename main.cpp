#include "BookList.h"
#include "borrowRequestsLinkedQueue.h"
using namespace std;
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

int main() { // -> mazen and 3okasha
             /*
                 - testing everything
              */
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
      } else {
        for (int i = 1; i <= count; i++) {
          int no, qty;
          cout << "Book #" << i << " - ";
          cout << "Enter book number to request borrow: ";
          cin >> no;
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
        while (!borrowQueue.isEmpty()) {
          int reqId = borrowQueue.getFrontRequestId();
          int qty = borrowQueue.getFrontQuantity();
          int bookNo = borrowQueue.dequeue();
          if (bookList.BorrowBook(bookNo, qty)) {
            cout << "Request #" << reqId << " -> ACCEPTED! (borrowed " << qty
                 << " copies)" << endl;
            bookList.printBookByNumber(bookNo);
          } else {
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
  } while (choise != "0");

  cout << "---------------------------------------";
  return 0;
}
