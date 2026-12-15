# 💰 Budget Tracker (Enhanced C Edition)

A fast, modular command-line personal finance tracker written in **C** — **modified and enhanced** with strict input hardening, overflow-safe memory management, atomic file persistence, and ready-to-use **Code::Blocks** project support.

> 🙏 **Credits & Attribution:**  
> Based on the original **Budget Tracker** created by **[@WassimBannout](https://github.com/WassimBannout/budget)** — modified and enhanced by **Juba Akdader & Group**.

---

## ✨ What's New in This Enhanced Version

* 🛡️ **Strict Monetary Validation:** Rejects non-finite floating-point values (`nan`, `inf`) and malformed numeric inputs.
* 🔢 **Safe Integer Bounds:** Enforces `INT_MAX` checks when parsing transaction IDs from CLI arguments.
* 📅 **Accurate Calendar & Leap-Year Checks:** Validates exact days per month (including leap years) and enforces valid `01–12` months in monthly summaries.
* ✂️ **Truncation & Overflow Protection:** Detects overlong interactive inputs instead of silently accepting truncated data, and protects dynamic array reallocation against integer overflow.
* 🧩 **One-Click Code::Blocks Support:** Includes a pre-configured `.cbp` project file for immediate building and running without manual IDE setup.

---

## 🚀 Core Features

* ➕ **Interactive CRUD:** Add, edit (safely on a copy before committing), and delete transactions by ID.
* 📋 **Formatted & Color-Coded Output:** Clean ANSI-colored terminal tables that automatically fall back to plain text when piped (`isatty()`).
* 🔃 **Multi-Mode Sorting & Filtering:** Sort by date or amount (ascending/descending) and perform case-insensitive category searches.
* 📊 **Summaries & Budget Alerts:** View overall or monthly (`YYYY-MM`) balances and set a monthly spending cap with automatic warnings at **80%** and **100%**.
* 💾 **Atomic Persistence:** Stores records in `budget.csv` (pipe-delimited) and settings in `budget.cfg` using temporary files + `rename()` to prevent data corruption.

---

## 🛠️ Build & Usage

### Code::Blocks
Double-click **`budget-enhanced.cbp`**, set CLI arguments via **Project → Set programs' arguments...** (e.g., `add`, `list`, `help`), and press **`F9`**.

### Terminal (`Makefile` / GCC)
```bash
make                              # Build optimized binary
./budget add                      # Add a transaction interactively
./budget list --sort-date-desc    # List sorted by newest date
./budget filter Food              # Filter by category
./budget edit 2                   # Edit transaction #2
./budget delete 3                 # Delete transaction #3
./budget summary --month 2026-12  # Monthly summary
./budget setlimit 1500            # Set monthly expense limit
