#include "storage.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

static bool fileReadable(const char *path) {
    ifstream in(path);
    return in.good();
}

static string trimSpaces(const string &s) {
    int i = 0, j = (int)s.size() - 1;
    while (i <= j && (s[i] == ' ' || s[i] == '\t')) i++;
    while (j >= i && (s[j] == ' ' || s[j] == '\t' || s[j] == '\r' || s[j] == '\n')) j--;
    if (i > j) return "";
    return s.substr(i, j - i + 1);
}

bool storage_ensureProductsFile() {
    if (fileReadable(PRODUCTS_FILE)) return true;
    ofstream out(PRODUCTS_FILE);
    if (!out) return false;
    out << "#id|name|category|qty|price|active\n";
    return true;
}

bool storage_ensureSalesFile() {
    if (fileReadable(SALES_FILE)) return true;
    ofstream out(SALES_FILE);
    if (!out) return false;
    out << "===== SALES / INVOICES =====\n";
    return true;
}

bool storage_ensureUsersFile() {
    if (fileReadable(USERS_FILE)) return true;
    ofstream out(USERS_FILE);
    if (!out) return false;
    out << "admin|123|ADMIN\n";
    return true;
}

bool storage_loadProducts(Product products[], int &count) {
    count = 0;
    storage_ensureProductsFile();

    ifstream in(PRODUCTS_FILE);
    if (!in) return false;

    string line;
    while (getline(in, line)) {
        line = trimSpaces(line);
        if (line.size() == 0) continue;
        if (line[0] == '#') continue;

        stringstream ss(line);
        string idS, nameS, catS, qtyS, priceS, activeS;

        if (!getline(ss, idS, '|')) continue;
        if (!getline(ss, nameS, '|')) continue;
        if (!getline(ss, catS, '|')) continue;
        if (!getline(ss, qtyS, '|')) continue;
        if (!getline(ss, priceS, '|')) continue;
        if (!getline(ss, activeS, '|')) activeS = "1";

        if (count >= MAX_PRODUCTS) break;

        Product p; initProduct(p);
        p.id = atoi(idS.c_str());
        copyText(p.name, sizeof(p.name), nameS.c_str());
        copyText(p.category, sizeof(p.category), catS.c_str());
        p.qty = atoi(qtyS.c_str());
        p.price = atof(priceS.c_str());
        p.active = (atoi(activeS.c_str()) != 0) ? 1 : 0;

        products[count++] = p;
    }
    return true;
}

bool storage_saveProducts(const Product products[], int count) {
    storage_ensureProductsFile();

    ofstream out(PRODUCTS_FILE);
    if (!out) return false;

    out << "#id|name|category|qty|price|active\n";
    for (int i = 0; i < count; i++) {
        const Product &p = products[i];
        out << p.id << "|"
            << p.name << "|"
            << p.category << "|"
            << p.qty << "|"
            << p.price << "|"
            << p.active
            << "\n";
    }
    return true;
}

bool storage_appendInvoiceText(const Invoice &inv) {
    storage_ensureSalesFile();

    ofstream out(SALES_FILE, ios::app);
    if (!out) return false;

    out << "\n----------------------------------------\n";
    out << "Invoice ID: " << inv.invoiceId << "\n";
    out << "DateTime  : " << inv.dateTime << "\n";
    out << "----------------------------------------\n";
    out << "Item\t\tQty\tPrice\tTotal\n";

    for (int i = 0; i < inv.itemCount; i++) {
        const CartItem &it = inv.items[i];
        double lineTotal = it.qty * it.unitPrice;
        out << it.name << "\t\t"
            << it.qty << "\t"
            << it.unitPrice << "\t"
            << lineTotal << "\n";
    }

    out << "----------------------------------------\n";
    out << "Grand Total: " << inv.grandTotal << "\n";
    out << "----------------------------------------\n";
    return true;
}

int storage_usernameExists(const string &username) {
    storage_ensureUsersFile();

    ifstream in(USERS_FILE);
    if (!in) return 0;

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string u, p, r;
        if (!getline(ss, u, '|')) continue;
        if (!getline(ss, p, '|')) continue;
        if (!getline(ss, r, '|')) continue;

        if (trimSpaces(u) == username) return 1;
    }
    return 0;
}

int storage_addUser(const string &username, const string &password, const string &role) {
    storage_ensureUsersFile();
    if (storage_usernameExists(username)) return 0;

    ofstream out(USERS_FILE, ios::app);
    if (!out) return 0;

    out << username << "|" << password << "|" << role << "\n";
    return 1;
}

int storage_validateLogin(const string &username, const string &password, string &outRole) {
    storage_ensureUsersFile();

    ifstream in(USERS_FILE);
    if (!in) return 0;

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string u, p, r;
        if (!getline(ss, u, '|')) continue;
        if (!getline(ss, p, '|')) continue;
        if (!getline(ss, r, '|')) continue;

        u = trimSpaces(u);
        p = trimSpaces(p);
        r = trimSpaces(r);

        if (u == username && p == password) {
            outRole = r;
            return 1;
        }
    }
    return 0;
}

