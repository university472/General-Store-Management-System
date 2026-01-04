#ifndef STORAGE_H
#define STORAGE_H

#include "models.h"
#include <string>

using namespace std;

bool storage_ensureProductsFile();
bool storage_ensureSalesFile();
bool storage_ensureUsersFile();

bool storage_loadProducts(Product products[], int &count);
bool storage_saveProducts(const Product products[], int count);

bool storage_appendInvoiceText(const Invoice &inv);

int  storage_usernameExists(const string &username);
int  storage_addUser(const string &username, const string &password, const string &role);
int  storage_validateLogin(const string &username, const string &password, string &outRole);

#endif

