# 📚 Library Management System

A console-based Library Management System built in **C++** that leverages custom linear data structures to manage book inventory and handle sequential borrow requests.

---

## ✨ Features

* **Inventory Management:** Add new books with unique IDs, titles, and stock quantities, or remove existing titles from the catalog.
* **Search & Display:** Look up specific books by their unique book number or print the entire library catalog.
* **Library Statistics:** View real-time metrics including the total number of unique titles and total available copies across the library.
* **Borrow Request Queue:** Submit borrow requests for one or multiple distinct books and quantities.
* **Batch Request Processing:** Process pending borrow requests in First-In, First-Out (FIFO) order, automatically validating stock availability and updating inventory counts.

---

## 🏗️ Data Structures & Architecture

This project avoids standard library containers (`std::list`, `std::queue`) in favor of custom pointer-based implementations with manual memory management:

1. **Singly Linked List (`BookList` & `BookNode`):**
   * Stores the library's book records (`bookNo`, `title`, `copies`).
   * Supports $O(n)$ insertion, deletion, lookup, traversal, and statistical aggregation, with a custom destructor to prevent memory leaks.
2. **Linked Queue (`borrowRequestsLinkedQueue` & `QueueNode`):**
   * Manages incoming borrow requests (`requestId`, `bookNo`, `quantity`) using `front` and `rear` pointers.
   * Ensures fair $O(1)$ `enqueue` and `dequeue` operations when handling user requests.

---

## 🚀 Getting Started

### Prerequisites
* A C++ compiler supporting C++11 or later (e.g., `g++`, `clang++`, or MSVC).

### Compilation & Execution

1. **Clone the repository:**
   ```bash
   git clone <YOUR_REPO_URL>
   cd <REPO_FOLDER_NAME>
   ```

2. **Compile the source code:**
   ```bash
   g++ -std=c++11 final.cpp -o library_system
   ```

3. **Run the application:**
   * **Linux / macOS:**
     ```bash
     ./library_system
     ```
   * **Windows:**
     ```cmd
     library_system.exe
     ```

---

## 📋 Menu Overview

| Option | Action | Description |
| :--- | :--- | :--- |
| `1` | **Add book** | Register a new book number, title, and initial copy count. |
| `2` | **Delete book** | Remove a book record from the linked list by its book number. |
| `3` | **Search book** | Find and display details for a specific book number. |
| `4` | **Print all books** | Display every book currently stored in the library. |
| `5` | **Show statistics** | Display total unique titles and total available copies. |
| `6` | **Request borrow** | Enqueue borrow requests for one or more books and quantities. |
| `7` | **Process borrow requests** | Dequeue and fulfill/reject all pending requests based on stock. |
| `8` | **Show Borrow Queue** | View all pending requests currently waiting in the queue. |
| `0` | **Exit** | Clean up allocated memory and exit the program. |
