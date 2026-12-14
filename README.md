# Library Management System (C++)

A console-based **Library Management System** built in C++ using custom **Singly Linked List** and **Linked Queue** data structures. The project is modularized into separate header (`.h`) and implementation (`.cpp`) files for clean separation of concerns and maintainability.

---

## Project Structure

```text
Library/
├── main.cpp                         # Menu interface & core application loop
├── BookNode.h                       # Node definition for the book linked list
├── BookNode.cpp                     # BookNode constructor implementation
├── BookList.h                       # Singly Linked List class declaration for inventory
├── BookList.cpp                     # Inventory operations (add, delete, search, borrow, stats)
├── QueueNode.h                      # Node definition for borrow requests
├── QueueNode.cpp                    # QueueNode constructor implementation
├── borrowRequestsLinkedQueue.h      # FIFO Linked Queue class declaration for requests
└── borrowRequestsLinkedQueue.cpp    # Queue operations (enqueue, dequeue, peek, print)
```

---

## Features & Data Structures

### 1. Book Inventory (`BookList` — Singly Linked List)
* **Add Book:** Inserts a new book with a unique book number, title, and positive copy count.
* **Delete Book:** Removes a book record from the linked list by its book number.
* **Search Book:** Looks up and displays a specific book's details.
* **Print All Books:** Traverses the linked list to display the entire library catalog.
* **Show Statistics:** Calculates the total number of unique titles and total available copies across all books.

### 2. Borrow Request System (`borrowRequestsLinkedQueue` — Linked Queue)
* **Request Borrow (Enqueue):** Allows users to queue borrow requests for one or multiple books along with the desired number of copies, automatically assigning an incremental `Request #ID`.
* **Process Borrow Requests (Dequeue — FIFO):** Processes pending requests in the exact order they were received:
  * **Accepted:** Deducts the requested copies from inventory if the book exists and has sufficient stock.
  * **Rejected:** Flags the request if the book is unavailable or lacks enough copies.
* **Show Borrow Queue:** Displays all currently queued borrow requests without modifying the queue.

---

## Getting Started

### Prerequisites
* A C++ compiler supporting C++11 or later (e.g., `g++`, `clang++`, or MSVC).

### Compilation & Execution
Because the project is split across multiple `.cpp` files, compile all source files together:

```bash
g++ -std=c++17 main.cpp BookNode.cpp BookList.cpp QueueNode.cpp borrowRequestsLinkedQueue.cpp -o library
```

Run the compiled executable:

* **Linux / macOS:**
  ```bash
  ./library
  ```
* **Windows (Command Prompt / PowerShell):**
  ```cmd
  library.exe
  ```

---

## Menu Options

```text
Library Management System Menu:
1. Add book
2. Delete book
3. Search book
4. Print all books
5. Show statistics
6. Request borrow
7. Process current borrow request
8. Show Borrow Queue
0. Exit
```

---

## Contributors

* **Tarek** — `BookNode` & `BookList`
* **Hossam** — `BookList`
* **Moamen Elmalky** — `QueueNode`, `borrowRequestsLinkedQueue` & multi-copy borrow logic
* **3okasha** — `borrowRequestsLinkedQueue` & `main` menu logic
* **Mazen** — `main` menu logic & system testing