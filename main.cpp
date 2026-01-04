#include <iostream>
#include <limits>
#include <string>
#include <conio.h>
#include <cstdlib>

#include "inventory.h"
#include "billing.h"
#include "storage.h"

using namespace std;

static void cls() { system("CLS"); }
static void pauseKey() { cout << "\nPress any key to continue..."; getch(); }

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

static string readLineStr(const char *prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

static int signupCashier() {
    cls();
    cout << "=== SIGNUP (CASHIER) ===\n";
    string u = readLineStr("Username (no spaces): ");
    string p = readLineStr("Password: ");

    if (u.size() < 3 || p.size() < 3) {
        cout << "Username/Password too short.\n";
        pauseKey();
        return 0;
    }

    if (storage_usernameExists(u)) {
        cout << "Username already exists.\n";
        pauseKey();
        return 0;
    }

    if (storage_addUser(u, p, "CASHIER")) {
        cout << "Signup successful. Now login.\n";
        pauseKey();
        return 1;
    }

    cout << "Signup failed.\n";
    pauseKey();
    return 0;
}

static int login(string &outUser, string &outRole) {
    cls();
    cout << "=== LOGIN ===\n";
    outUser = readLineStr("Username: ");
    string pass = readLineStr("Password: ");

    if (storage_validateLogin(outUser, pass, outRole)) {
        cout << "Login success. Role: " << outRole << "\n";
        pauseKey();
        return 1;
    }
    cout << "Login failed.\n";
    pauseKey();
    return 0;
}

int main() {
    storage_ensureUsersFile();  // creates default admin if file missing
    inventory_init();

    while (true) {
        cls();
        cout << "===== GENERAL STORE SYSTEM =====\n";
        cout << "1. Login\n";
        cout << "2. Signup (Cashier)\n";
        cout << "0. Exit\n";

        int ch = readInt("Select: ");
        if (ch == 0) break;

        if (ch == 2) {
            signupCashier();
            continue;
        }

        if (ch == 1) {
            string user, role;
            if (!login(user, role)) continue;

            while (true) {
                cls();
                cout << "Logged in as: " << user << " (" << role << ")\n\n";

                if (role == "ADMIN") {
                    cout << "1. Admin (Inventory)\n";
                    cout << "2. Cashier (Billing)\n";
                    cout << "0. Logout\n";

                    int c2 = readInt("Select: ");
                    if (c2 == 0) break;
                    if (c2 == 1) inventory_adminMenu();
                    else if (c2 == 2) billing_cashierMenu();
                    else { cout << "Invalid.\n"; pauseKey(); }
                } else { // CASHIER
                    cout << "1. Cashier (Billing)\n";
                    cout << "0. Logout\n";

                    int c2 = readInt("Select: ");
                    if (c2 == 0) break;
                    if (c2 == 1) billing_cashierMenu();
                    else { cout << "Invalid.\n"; pauseKey(); }
                }
            }
        }
    }

    inventory_shutdown();
    cls();
    cout << "Goodbye.\n";
    return 0;
}

