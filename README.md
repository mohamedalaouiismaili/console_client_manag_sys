# Simple Inventory and Invoicing System

A lightweight, console-based C++ application designed to manage product inventory, process customer orders, and automatically generate formatted invoices. It includes real-time stock deductions, automatic VAT (TVA) calculation, and low-stock alerts.

## 🚀 Features

* **Inventory Initialization:** Register multiple products into the system with their reference, designation, initial stock quantity, low-stock threshold, and unit price (HT).
* **Order Processing:** Process client orders by verifying product availability. The system prevents over-ordering if the requested quantity exceeds the available stock.
* **Automated Invoicing:** Generates a clean, tabulated invoice for each client showing the purchased items, quantities, unit prices, and total amounts.
* **Tax Calculation:** Automatically calculates the Total HT (Pre-tax) and Total TTC (Post-tax) using a standard 20% VAT/TVA rate.
* **Smart Stock Alerts:** After every order, the system checks the inventory and triggers a warning for any product that has fallen to or below its designated restock threshold.
* **Multi-Client Support:** Seamlessly process multiple clients one after another without restarting the application.

## 🛠️ Prerequisites

To compile and run this program, you will need a C++ compiler that supports C++11 or higher. Examples include:
* [GCC (g++)](https://gcc.gnu.org/)
* [Clang](https://clang.llvm.org/)
* [MSVC (Microsoft Visual C++)](https://visualstudio.microsoft.com/)

## ⚙️ Compilation and Execution

1. Save the source code to a file named `main.cpp`.
2. Open your terminal or command prompt.
3. Navigate to the directory where you saved the file.
4. Compile the code using the following command:
   ```bash
   g++ -o inventory_system main.cpp
