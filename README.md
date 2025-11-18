# 🍽️ Restaurant Order Management System (C)

A C-based Command Line Interface (CLI) application that simulates a restaurant order management system.  
This project demonstrates structured programming, file I/O operations, recursion, and dynamic data manipulation using arrays and structs.

## Features
The system supports full restaurant order management operations.

### Order Operations
* **Add a New Order:** Table, meal, date, status, and price fields.
* **Update Existing Orders:** Modify any order field.
* **Search Orders:** By meal name or by date.
* **List In-Progress Orders:** Filter by status = "Loading".
* **List All Orders:** Display formatted results.

### Revenue Analysis
* **Recursive Total Revenue Calculation:**  
  Computes earnings from completed orders only.
* **Alternative Calculation:**  
  Shows total revenue if *all* orders were considered (including Loading/Canceled).

### File I/O
* Loads initial data from `orders.txt`.
* Automatically saves all changes back to the file when exiting.
* Uses `fprintf`, `fgets`, and `strtok` for parsing and writing.

## Requirements
* **C Compiler:** GCC or Clang  
* Basic understanding of CLI programs

## Future Plans (To-Do)
* [ ] **ID Validation:** Prevent duplicate IDs during new order creation.
* [ ] **Table Management:** Add a feature to check table availability.
* [ ] **Advanced Reporting:** Export daily or monthly revenue reports to CSV.
