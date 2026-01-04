#ifndef INVENTORY_H
#define INVENTORY_H

#include "models.h"
#include <string>      // <-- REQUIRED for string type

using namespace std;

void inventory_init();
void inventory_shutdown();

void inventory_adminMenu();

// For billing
int  inventory_getProductById(int id, Product &out);
int  inventory_decreaseStock(int id, int qty);

// Listing + searching by name
void inventory_printActiveProducts();
int  inventory_searchActiveByName(const string &query, int resultIds[], int &resultCount);

// Auto ID
int  inventory_nextId();

#endif

