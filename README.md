# Supermarket Management System (C-Core)

[![C Language](https://img.shields.io/badge/Language-C99-00599C.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Data Structures](https://img.shields.io/badge/Data-Linked%20Lists-purple.svg)]()
[![Memory Management](https://img.shields.io/badge/Memory-Dynamic%20Allocation-orange.svg)]()
[![File I/O](https://img.shields.io/badge/Persistence-Binary%20%26%20Text-green.svg)]()
[![Bitwise](https://img.shields.io/badge/Optimization-Bitwise%20Compression-red.svg)]()
[![License: MIT](https://img.shields.io/badge/License-Personal-blue.svg)](#license)

A robust, low-level **Retail Management System** designed to demonstrate advanced C programming concepts.
This solution simulates a full supermarket workflow, focusing on efficient memory management, data persistence, and algorithmic logic.

Recently refactored from static arrays to a **Dynamic Linked List Architecture** to support infinite scalability.

---

## 🏗️ System Architecture

This project is architected using a **Modular C Design**, separating data structures, file handling, and business logic:

### 1. 📦 Core Data Structures (Generic)
* **Linked Lists:** A generic implementation (`GeneralList.c`) used to manage both Products and Customers dynamically.
* **Polymorphism Simulation:** Uses `void*` and function pointers (VTable) to handle generic printing and freeing of resources.
* **Dynamic Memory:** Extensive use of `malloc`, `realloc`, and `free` to ensure zero memory leaks.

### 2. 🛒 Business Logic Modules
* **Supermarket Controller:** Manages the interaction between inventory (Products) and users (Customers).
* **Shopping Cart System:** Allows customers to add items, calculates totals, and manages stock reduction upon purchase.
* **Club Members:** Distinguishes between regular customers and VIP members (who receive special discounts).

---

## 🧠 Core Features

### 📦 Product Management
* **Dynamic Inventory**: Add and Remove products dynamically using Linked Lists.
* **Smart Barcodes**: Generates unique barcodes with prefixes based on product type (e.g., `FR` for Fruit, `SH` for Shelf).
* **Stock Control**: Updates quantities in real-time as customers shop.

### 💾 Advanced Persistence (File I/O)
* **Hybrid Storage**:
  * **Text Files**: For human-readable Customer data.
  * **Binary Files**: For efficient Product storage.
* **Data Compression**: Implements **Bitwise Operations** to compress product data (e.g., storing product counts and name lengths in single bytes) to save disk space.

### 🛍️ Shopping Simulation
* **Cart Management**: Customers can fill carts with items.
* **Checkout Process**: Calculates totals, applies discounts for Club Members, updates global inventory, and generates a receipt.
* **Crash Recovery**: Loads the entire state from files upon startup and saves state upon exit.

---

## 🚀 Tech Stack

| Component | Technologies |
|-----------|--------------|
| **Core Language** | C (Standard C99) |
| **Data Structures** | Singly Linked Lists, Structs, Enums |
| **Memory** | Manual Heap Management (malloc/free) |
| **Persistence** | Binary I/O, Text I/O, Bitwise Compression |
| **Interface** | CLI (Command Line Interface) |
| **Compiler** | GCC |

---

## 🧪 Development Philosophy

This project serves as a deep dive into **Systems Programming** and low-level logic.

Key achievements include:
* **Refactoring Legacy Code**: Successfully migrated the entire codebase from fixed-size Arrays to dynamic Linked Lists without breaking functionality.
* **Memory Safety**: Implemented a `freeAllResources()` mechanism to ensure a clean exit with no memory leaks using recursive list traversal.
* **Optimization**: Utilized bit-shifting (`<<`, `>>`) to compress file size, demonstrating understanding of computer architecture constraints.

---

## 🗺️ Roadmap

- [x] Basic CRUD for Products and Customers
- [x] Shopping Cart & Checkout Logic
- [x] File Persistence (Binary & Text)
- [x] **Refactor:** Migrate from Arrays to Linked Lists
- [x] **Feature:** Remove Product by Barcode
- [ ] Implement Sorting (Merge Sort for Linked Lists)
- [ ] Add Search Optimization (Hash Tables)

---

## 📄 License

**Personal Academic Project**
Developed by Ziv Gohasi & Mohammad Abbas.
