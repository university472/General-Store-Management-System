#include "billing.h"
#include "inventory.h"
#include "storage.h"
#include "models.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <ctime>
#include <conio.h>
#include <cstdlib>

using namespace std;

static void cls() { system("CLS"); }               // [web:379]
static void pauseKey() { cout << "\nPress any key to continue..."; getch(); } // [web:379]

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int readInt(const char *prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) { clearInput(); return x; }
        clearInput();
        cout << "Invalid input. Try again.\n";
    }
}

static string readStringLine(const char *prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

static void nowDateTime(char out[25]) {
    time_t t = time(NULL);
    tm *tmv = localtime(&t);
    strftime(out, 25, "%Y-%m-%d %H:%M:%S", tmv);
}

static long makeInvoiceId() { return (long)time(NULL); }

static int findCartIndex(CartItem cart[], int cartCount, int productId) {
    for (int i = 0; i < cartCount; i++) {
        if (cart[i].productId == productId) return i;
    }
    return -1;
}

static double cartTotal(const CartItem cart[], int cartCount) {
    double t = 0.0;
    for (int i = 0; i < cartCount; i++) t += cart[i].qty * cart[i].unitPrice;
    return t;
}

static void printCart(const CartItem cart[], int cartCount) {
    cout << "\n--- Cart ---\n";
    if (cartCount == 0) { cout << "Empty.\n"; return; }

    cout << left
         << setw(26) << "Name"
         << setw(6)  << "Qty"
         << setw(8)  << "Price"
         << setw(10) << "Total"
         << "\n";

    for (int i = 0; i < cartCount; i++) {
        double lt = cart[i].qty * cart[i].unitPrice;
        cout << left
             << setw(26) << cart[i].name
             << setw(6)  << cart[i].qty
             << setw(8)  << cart[i].unitPrice
             << setw(10) << lt
             << "\n";
    }
    cout << "Grand Total: " << cartTotal(cart, cartCount) << "\n";
}

static int addToCartByName(CartItem cart[], int &cartCount) {
    if (cartCount >= MAX_CART_ITEMS) { cout << "Cart full.\n"; pauseKey(); return 0; }

    string q = readStringLine("Enter product name (or part): ");
    int ids[MAX_PRODUCTS], cnt = 0;

    if (!inventory_searchActiveByName(q, ids, cnt)) {
        cout << "No product found.\n";
        pauseKey();
        return 0;
    }

    cls();
    cout << "Matches found: " << cnt << "\n\n";
    cout << left
         << setw(4)  << "No"
         << setw(6)  << "ID"
         << setw(26) << "Name"
         << setw(6)  << "Qty"
         << setw(8)  << "Price"
         << "\n";

    for (int i = 0; i < cnt; i++) {
        Product p;
        inventory_getProductById(ids[i], p);
        cout << left
             << setw(4)  << (i + 1)
             << setw(6)  << p.id
             << setw(26) << p.name
             << setw(6)  << p.qty
             << setw(8)  << p.price
             << "\n";
    }

    int no = readInt("\nSelect product No: ");
    if (no < 1 || no > cnt) {
        cout << "Invalid selection.\n";
        pauseKey();
        return 0;
    }

    int selectedId = ids[no - 1];
    Product p;
    if (!inventory_getProductById(selectedId, p) || p.active == 0) {
        cout << "Product not available.\n";
        pauseKey();
        return 0;
    }

    cout << "Selected: " << p.name << " | Stock: " << p.qty << " | Price: " << p.price << "\n";
    int qty = readInt("Enter quantity: ");
    if (qty <= 0) { cout << "Invalid qty.\n"; pauseKey(); return 0; }
    if (qty > p.qty) { cout << "Not enough stock.\n"; pauseKey(); return 0; }

    int idx = findCartIndex(cart, cartCount, selectedId);
    if (idx >= 0) {
        if (cart[idx].qty + qty > p.qty) {
            cout << "Not enough stock for combined qty.\n";
            pauseKey();
            return 0;
        }
        cart[idx].qty += qty;
        cout << "Updated in cart.\n";
        pauseKey();
        return 1;
    }

    CartItem it; initCartItem(it);
    it.productId = selectedId;
    copyText(it.name, sizeof(it.name), p.name);
    it.qty = qty;
    it.unitPrice = p.price;

    cart[cartCount++] = it;
    cout << "Added.\n";
    pauseKey();
    return 1;
}

static int removeFromCart(CartItem cart[], int &cartCount) {
    if (cartCount == 0) { cout << "Cart empty.\n"; pauseKey(); return 0; }

    cout << "\nRemove item by selecting No from cart:\n";
    for (int i = 0; i < cartCount; i++) {
        cout << (i + 1) << ") " << cart[i].name << " (Qty: " << cart[i].qty << ")\n";
    }

    int no = readInt("Select No to remove: ");
    if (no < 1 || no > cartCount) { cout << "Invalid.\n"; pauseKey(); return 0; }

    int idx = no - 1;
    for (int i = idx; i < cartCount - 1; i++) cart[i] = cart[i + 1];
    cartCount--;

    cout << "Removed.\n";
    pauseKey();
    return 1;
}

static int checkout(const CartItem cart[], int cartCount) {
    if (cartCount == 0) { cout << "Cart empty.\n"; pauseKey(); return 0; }

    // stock verify
    for (int i = 0; i < cartCount; i++) {
        Product p;
        if (!inventory_getProductById(cart[i].productId, p) || p.active == 0) {
            cout << "Product missing: " << cart[i].productId << "\n";
            pauseKey();
            return 0;
        }
        if (cart[i].qty > p.qty) {
            cout << "Stock changed. Not enough for: " << p.name << "\n";
            pauseKey();
            return 0;
        }
    }

    // reduce stock
    for (int i = 0; i < cartCount; i++) {
        if (!inventory_decreaseStock(cart[i].productId, cart[i].qty)) {
            cout << "Stock update failed.\n";
            pauseKey();
            return 0;
        }
    }

    // invoice text
    Invoice inv; initInvoice(inv);
    inv.invoiceId = makeInvoiceId();
    nowDateTime(inv.dateTime);
    inv.itemCount = cartCount;
    for (int i = 0; i < cartCount; i++) inv.items[i] = cart[i];
    inv.grandTotal = cartTotal(cart, cartCount);

    // append invoice to text file in ios::app mode [web:85]
    storage_appendInvoiceText(inv);

    cls();
    cout << "=== BILL / INVOICE ===\n";
    cout << "Invoice ID: " << inv.invoiceId << "\n";
    cout << "DateTime  : " << inv.dateTime << "\n";
    printCart(cart, cartCount);
    pauseKey();
    return 1;
}

static void newSale() {
    CartItem cart[MAX_CART_ITEMS];
    int cartCount = 0;
    for (int i = 0; i < MAX_CART_ITEMS; i++) initCartItem(cart[i]);

    while (true) {
        cls();
        cout << "=== CASHIER / NEW SALE ===\n";
        cout << "1. Add item (search by name)\n";
        cout << "2. Remove item\n";
        cout << "3. View cart\n";
        cout << "4. Checkout\n";
        cout << "0. Cancel\n";

        int ch = readInt("Select: ");
        if (ch == 0) { cout << "Cancelled.\n"; pauseKey(); break; }
        if (ch == 1) { cls(); addToCartByName(cart, cartCount); }
        else if (ch == 2) { cls(); removeFromCart(cart, cartCount); }
        else if (ch == 3) { cls(); printCart(cart, cartCount); pauseKey(); }
        else if (ch == 4) { cls(); if (checkout(cart, cartCount)) break; }
        else { cout << "Invalid.\n"; pauseKey(); }
    }
}

void billing_cashierMenu() {
    while (true) {
        cls();
        cout << "=== CASHIER MENU ===\n";
        cout << "1. New sale\n";
        cout << "2. View active products\n";
        cout << "0. Back\n";

        int ch = readInt("Select: ");
        if (ch == 0) break;
        if (ch == 1) newSale();
        else if (ch == 2) { cls(); inventory_printActiveProducts(); pauseKey(); }
        else { cout << "Invalid.\n"; pauseKey(); }
    }
}

