#include "inventory.h"
#include "storage.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <conio.h>
#include <cstdlib>

using namespace std;

static Product g_products[MAX_PRODUCTS];
static int g_count = 0;

// ---------- screen helpers (CLS + key) ----------
static void cls() { system("CLS"); } // Windows [web:379]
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

static double readDouble(const char *prompt) {
    double x;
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

static string toLowerStr(string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = char(s[i] - 'A' + 'a');
    }
    return s;
}

void inventory_init() {
    storage_ensureProductsFile();
    storage_ensureSalesFile();
    storage_loadProducts(g_products, g_count);
}

void inventory_shutdown() {
    storage_saveProducts(g_products, g_count);
}

int inventory_nextId() {
    int mx = 0;
    for (int i = 0; i < g_count; i++) {
        if (g_products[i].id > mx) mx = g_products[i].id;
    }
    return mx + 1;
}

int inventory_getProductById(int id, Product &out) {
    for (int i = 0; i < g_count; i++) {
        if (g_products[i].id == id) {
            out = g_products[i];
            return 1;
        }
    }
    return 0;
}

int inventory_decreaseStock(int id, int qty) {
    for (int i = 0; i < g_count; i++) {
        if (g_products[i].id == id) {
            if (g_products[i].active == 0) return 0;
            if (qty <= 0) return 0;
            if (g_products[i].qty < qty) return 0;

            g_products[i].qty -= qty;
            storage_saveProducts(g_products, g_count);
            return 1;
        }
    }
    return 0;
}

void inventory_printActiveProducts() {
    cout << "\n--- Active Products ---\n";
    cout << left
         << setw(6)  << "ID"
         << setw(26) << "Name"
         << setw(14) << "Category"
         << setw(6)  << "Qty"
         << setw(8)  << "Price"
         << "\n";

    for (int i = 0; i < g_count; i++) {
        const Product &p = g_products[i];
        if (p.active == 0) continue;
        cout << left
             << setw(6)  << p.id
             << setw(26) << p.name
             << setw(14) << p.category
             << setw(6)  << p.qty
             << setw(8)  << p.price
             << "\n";
    }
}

int inventory_searchActiveByName(const string &query, int resultIds[], int &resultCount) {
    resultCount = 0;
    string q = toLowerStr(query);

    for (int i = 0; i < g_count; i++) {
        const Product &p = g_products[i];
        if (p.active == 0) continue;

        string n = toLowerStr(string(p.name));
        if (n.find(q) != string::npos) {
            if (resultCount < MAX_PRODUCTS) {
                resultIds[resultCount++] = p.id;
            }
        }
    }
    return (resultCount > 0) ? 1 : 0;
}

// ---------- admin features ----------
static void listProducts(int showInactive) {
    cout << "\n--- Products ---\n";
    cout << left
         << setw(6)  << "ID"
         << setw(26) << "Name"
         << setw(14) << "Category"
         << setw(6)  << "Qty"
         << setw(8)  << "Price"
         << setw(8)  << "Active"
         << "\n";

    for (int i = 0; i < g_count; i++) {
        const Product &p = g_products[i];
        if (!showInactive && p.active == 0) continue;
        cout << left
             << setw(6)  << p.id
             << setw(26) << p.name
             << setw(14) << p.category
             << setw(6)  << p.qty
             << setw(8)  << p.price
             << setw(8)  << (p.active ? "Yes" : "No")
             << "\n";
    }
    pauseKey();
}

static void addProduct() {
    if (g_count >= MAX_PRODUCTS) {
        cout << "Database full.\n";
        pauseKey();
        return;
    }

    Product p; initProduct(p);

    p.id = inventory_nextId();
    cout << "Auto Product ID: " << p.id << "\n";

    string name = readStringLine("Enter name: ");
    copyText(p.name, sizeof(p.name), name.c_str());

    string cat = readStringLine("Enter category: ");
    copyText(p.category, sizeof(p.category), cat.c_str());

    p.qty = readInt("Enter quantity: ");
    p.price = readDouble("Enter price: ");
    p.active = 1;

    g_products[g_count++] = p;
    storage_saveProducts(g_products, g_count);

    cout << "Product added.\n";
    pauseKey();
}

static void makeInactive() {
    int id = readInt("Enter product ID to make inactive: ");
    for (int i = 0; i < g_count; i++) {
        if (g_products[i].id == id) {
            g_products[i].active = 0;
            storage_saveProducts(g_products, g_count);
            cout << "Done. Product inactive now.\n";
            pauseKey();
            return;
        }
    }
    cout << "Not found.\n";
    pauseKey();
}

static void updateProduct() {
    int id = readInt("Enter product ID to update: ");
    for (int i = 0; i < g_count; i++) {
        if (g_products[i].id == id) {
            if (g_products[i].active == 0) {
                cout << "This product is inactive.\n";
                pauseKey();
                return;
            }
            cout << "Current: " << g_products[i].name << " | Qty=" << g_products[i].qty << " | Price=" << g_products[i].price << "\n";
            g_products[i].qty = readInt("New quantity: ");
            g_products[i].price = readDouble("New price: ");
            storage_saveProducts(g_products, g_count);
            cout << "Updated.\n";
            pauseKey();
            return;
        }
    }
    cout << "Not found.\n";
    pauseKey();
}

static void searchByNameAdmin() {
    string q = readStringLine("Enter name (or part): ");
    int ids[MAX_PRODUCTS], cnt = 0;

    if (!inventory_searchActiveByName(q, ids, cnt)) {
        cout << "No match.\n";
        pauseKey();
        return;
    }

    cout << "\nMatches:\n";
    for (int i = 0; i < cnt; i++) {
        Product p;
        if (inventory_getProductById(ids[i], p)) {
            cout << i + 1 << ") " << p.name << "  (ID: " << p.id << ", Qty: " << p.qty << ", Price: " << p.price << ")\n";
        }
    }
    pauseKey();
}

void inventory_adminMenu() {
    while (true) {
        cls();
        cout << "=== ADMIN / INVENTORY ===\n";
        cout << "1. List active products\n";
        cout << "2. List including inactive\n";
        cout << "3. Add product (Auto ID)\n";
        cout << "4. Update product (qty/price)\n";
        cout << "5. Make inactive (soft delete)\n";
        cout << "6. Search product by name\n";
        cout << "0. Back\n";

        int ch = readInt("Select: ");
        if (ch == 0) break;

        if (ch == 1) { cls(); listProducts(0); }
        else if (ch == 2) { cls(); listProducts(1); }
        else if (ch == 3) { cls(); addProduct(); }
        else if (ch == 4) { cls(); updateProduct(); }
        else if (ch == 5) { cls(); makeInactive(); }
        else if (ch == 6) { cls(); searchByNameAdmin(); }
        else { cout << "Invalid.\n"; pauseKey(); }
    }
}

