# General Store System (C++)

## Project Overview
This is a console-based General Store Management System built in C++.  
It supports two roles: **ADMIN** (inventory management) and **CASHIER** (billing/sales).  
Data is stored in simple text files for products, users, and sales invoices.

## Modules / Files
- `main.cpp`
  - Entry point of the system.
  - Handles login/signup flow and role-based menus.

- `models.h`
  - Contains core structures: `Product`, `CartItem`, `Invoice`.
  - Defines constants like `MAX_PRODUCTS`, `MAX_CART_ITEMS` and file names.

- `inventory.h` + `inventory.cpp`
  - Inventory features for ADMIN:
    - Add product (auto ID)
    - Update quantity & price
    - Make product inactive (soft delete)
    - List/search products

- `billing.h` + `billing.cpp`
  - Cashier features:
    - Create new sale
    - Add items by searching product name
    - Remove items from cart
    - Checkout (generates invoice & reduces stock)

- `storage.h` + `storage.cpp`
  - File handling for:
    - `products.txt` (product database)
    - `users.txt` (login system)
    - `sales.txt` (invoices/history)

## Features
### Authentication
- Login system using `users.txt`.
- Signup allowed for **Cashier** users.
- Default admin is created automatically if `users.txt` is missing:
  - Username: `admin`
  - Password: `123`

### Admin (Inventory)
- List active products / list all (including inactive)
- Add product with auto-generated ID
- Update product quantity and price
- Soft delete product (inactive)
- Search product by name (partial match)

### Cashier (Billing)
- New sale with cart system
- Add item by searching product name
- Remove item from cart
- Checkout:
  - Validates stock
  - Deducts stock from inventory
  - Generates invoice and appends it to `sales.txt`

## Data Files (Auto Created)
These files are created automatically if missing:
- `products.txt` (format: `id|name|category|qty|price|active`)
- `users.txt` (format: `username|password|role`)
- `sales.txt` (invoice log)

## How It Works (Flow)
1. Program starts and ensures required files exist.
2. User chooses Login or Signup (Cashier).
3. After login:
   - ADMIN can open Inventory menu or Billing menu.
   - CASHIER can open Billing menu only.
4. Checkout writes invoice to `sales.txt` and updates `products.txt`.

## How to Run
### Requirements
- Windows (because `conio.h` and `system("CLS")` are used)
- Any C++ compiler (MinGW / g++ recommended)

### Compile (g++)
If all `.cpp` files are in the same folder:
```bash
g++ *.cpp -o store.exe

