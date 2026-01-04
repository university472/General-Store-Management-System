#ifndef MODELS_H
#define MODELS_H

#include <cstring>
#include <cstdlib>

using namespace std; // (aapke teacher ki demand)

const int MAX_PRODUCTS   = 200;
const int MAX_CART_ITEMS = 50;

const char PRODUCTS_FILE[] = "products.txt";
const char SALES_FILE[]    = "sales.txt";
const char USERS_FILE[]    = "users.txt";

struct Product {
    int id;
    char name[40];
    char category[20];
    int qty;
    double price;
    int active; // 1 active, 0 inactive
};

struct CartItem {
    int productId;
    char name[40];
    int qty;
    double unitPrice;
};

struct Invoice {
    long invoiceId;
    char dateTime[25];
    CartItem items[MAX_CART_ITEMS];
    int itemCount;
    double grandTotal;
};

// ---- helper functions (procedural) ----
inline void copyText(char *dst, int cap, const char *src) {
    if (!dst || cap <= 0) return;
    if (!src) { dst[0] = '\0'; return; }
    strncpy(dst, src, cap - 1);
    dst[cap - 1] = '\0';
}

inline void initProduct(Product &p) {
    p.id = 0; p.qty = 0; p.price = 0.0; p.active = 0;
    p.name[0] = '\0';
    p.category[0] = '\0';
}

inline void initCartItem(CartItem &c) {
    c.productId = 0; c.qty = 0; c.unitPrice = 0.0;
    c.name[0] = '\0';
}

inline void initInvoice(Invoice &inv) {
    inv.invoiceId = 0;
    inv.dateTime[0] = '\0';
    inv.itemCount = 0;
    inv.grandTotal = 0.0;
    for (int i = 0; i < MAX_CART_ITEMS; i++) initCartItem(inv.items[i]);
}

#endif

