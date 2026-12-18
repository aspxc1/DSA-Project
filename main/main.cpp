#include <iostream>
#include <fstream>
#include <string>

#include "../header/FileManager.h"
#include "../header/Customer.h"
#include "../header/Admin.h"

using namespace std;

static int readInt(int lowest, int highest) {
    while (true) {
        string s;
        getline(cin, s);
        try {
            double d = stod(s);
            if (d >= lowest && d <= highest && d == (int)d) {
                return (int)d;
            }
        } catch (...) {
        }
        cout << "Invalid. Enter a whole number between " << lowest << " and " << highest << endl;
    }
}

static double readDouble(double lowest, double highest) {
    while (true) {
        string s;
        getline(cin, s);
        try {
            double d = stod(s);
            if (d >= lowest && d <= highest) {
                return d;
            }
        } catch (...) {
        }
        cout << "Invalid. Enter a number between " << lowest << " and " << highest << endl;
    }
}

static bool hasComma(const string& s) {
    for (char ch : s) {
        if (ch == ',') {
            return true;
        }
    }
    return false;
}

static string readText() {
    while (true) {
        string s;
        getline(cin, s);
        if (!s.empty() && !hasComma(s)) {
            return s;
        }
        cout << "Invalid. It must not be empty or contain commas." << endl;
    }
}

static void buy(Customer& c) {
    c.displayProducts();
    cout << "Enter product ID: ";
    string pid = readText();

    Product* p = FileManager::getProducts().findById(pid);
    if (p == nullptr) {
        cout << "Product " << pid << " does not exist." << endl;
        return;
    }
    if (p->getStock() <= 0) {
        cout << p->getName() << " is out of stock." << endl;
        return;
    }

    cout << "Enter quantity: ";
    int qty = readInt(1, 1000);
    if (qty > p->getStock()) {
        cout << "Only " << p->getStock() << " units of " << p->getName()
             << " available." << endl;
        return;
    }

    cout << "RECEIPT:" << endl;
    if (c.buyProduct(pid, qty)) {
        cout << "Purchase successful." << endl;
    } else {
        cout << "Purchase failed." << endl;
    }
}

static void returnOrder(Customer& c) {
    cout << "Your orders:" << endl;
    c.displayOrderReceipts();

    cout << "Enter order ID to return: ";
    string oid = readText();
    Order* o = FileManager::getOrders().findById(oid);
    if (o == nullptr) {
        cout << "Order '" << oid << "' does not exist." << endl;
        return;
    }
    if (o->getCustomerId() != c.getId()) {
        cout << "Different customer's order." << endl;
        return;
    }
    if (o->getQuantity() <= 0) {
        cout << "Everything in this order was returned." << endl;
        return;
    }

    cout << "Quantity to return (upto " << o->getQuantity() << "): ";
    int qty = readInt(1, o->getQuantity());
    string productId = o->getProductId();

    if (c.returnProduct(oid, qty)) {
        cout << "Return successful. Updated order:" << endl;
        o->displayReceipt();
        Product* p = FileManager::getProducts().findById(productId);
        if (p != nullptr) p->displayStock();
        else cout << "Product wasn't found" << endl;
    } else {
        cout << "Return failed." << endl;
    }
}

static void customerMenu(Customer& c, FileManager& fm) {
    while (true) {
        cout << "CUSTOMER MENU" << endl;
        cout << "1. Display available products" << endl;
        cout << "2. Buy a product" << endl;
        cout << "3. Return a product" << endl;
        cout << "4. View receipts" << endl;
        cout << "0. Sign out" << endl;
        cout << "Choice: ";
        int ch = readInt(0, 4);

        switch (ch) {
            case 1: c.displayProducts(); break;
            case 2: buy(c); fm.saveAll(); break;
            case 3: returnOrder(c); fm.saveAll(); break;
            case 4: c.displayOrderReceipts(); break;
            case 0: return;
        }
    }
}

static void addNewProduct(Admin& a) {
    cout << "Product name: ";
    string name = readText();
    cout << "Unit price: ";
    double price = readDouble(0.01, 1000);
    cout << "Opening stock: ";
    int stock = readInt(0, 1000);
    cout << "Category: ";
    string category = readText();
    a.addProduct(name, price, stock, category);
}

static void editProduct(Admin& a) {
    cout << "Product ID to edit: ";
    string id = readText();
    Product* p = FileManager::getProducts().findById(id);
    if (p == nullptr) {
        cout << "Product " << id << " not found." << endl;
        return;
    }
    cout << "Current: "; p->display();
    cout << "Enter the new values:" << endl;
    cout << "New name: ";
    string name = readText();
    cout << "New price: ";
    double price = readDouble(0.01, 1000);
    cout << "New stock: ";
    int stock = readInt(0, 1000);
    cout << "New category: ";
    string category = readText();
    a.modifyProduct(id, name, price, stock, category);
}

static void removeProduct(Admin& a) {
    cout << "Product ID to remove: ";
    string id = readText();
    Product* p = FileManager::getProducts().findById(id);
    if (p == nullptr) {
        cout << "Product " << id << " not found." << endl;
        return;
    }
    cout << "Product to be deleted: "; p->display();
    cout <<"Confirm deletion? (yes/no): )";
    string ans;
    getline(cin, ans);
    if (ans == "yes"|| ans == "Yes" || ans == "y" || ans == "Y") {
        a.delProduct(id);
    } else {
        cout << "Deletion cancelled." << endl;
    }
}

static void applyDiscount(Admin& a) {
    cout << "Category to discount: ";
    string category = readText();
    cout << "Discount percentage: ";
    double percent = readDouble(0.0, 100.0);
    a.applyCategoryDiscount(category, percent / 100.0);
}

static void showLowStock(Admin& a) {
    cout << "Show products with stock below: ";
    int lowerStock = readInt(0, 1000);
    a.lowStockReport(lowerStock);
}

static void showOrderCount(Admin& a) {
    cout << "Customer ID: ";
    string cid = readText();
    if (FileManager::getCustomers().findById(cid) == nullptr) {
        cout << "Customer '" << cid << "' doesn't exist." << endl;
        return;
    }
    a.customerOrderReport(cid);
}

static void adminMenu(Admin& a, FileManager& fm) {
    while (true) {
        cout << "ADMIN MENU"<< endl;
        cout << "1. Display all products" << endl;
        cout << "2. Add product" << endl;
        cout << "3. Adjust product" << endl;
        cout << "4. Delete product" << endl;
        cout << "5. Apply discount to a category" << endl;
        cout << "6. Low stock report" << endl;
        cout << "7. Customer order count" << endl;
        cout << "0. Sign out" << endl;
        cout << "Choice: ";
        int ch = readInt(0, 7);

        switch (ch) {
            case 1: a.displayProducts(); break;
            case 2: addNewProduct(a); fm.saveAll(); break;
            case 3: editProduct(a); fm.saveAll(); break;
            case 4: removeProduct(a); fm.saveAll(); break;
            case 5: applyDiscount(a); fm.saveAll(); break;
            case 6: showLowStock(a); break;
            case 7: showOrderCount(a); break;
            case 0: return;
        }
    }
}

static void registerCustomer(FileManager& fm) {
    cout << "Choose a username: ";
    string name = readText();
    cout << "Choose a password (at least 5 characters): ";
    string pw = readText();
    if (pw.length() < 5) {
        cout << "Password must be at least 5 characters." << endl;
        return;
    }
    Customer c;
    if (c.registerUser(name, pw)) {
        cout << "Registration successful. Your customer ID is " << c.getId() << endl;
        fm.saveAll();
    } else {
        cout << "That username is already taken." << endl;
    }
}

static void customerSignIn(FileManager& fm) {
    cout << "Username: ";
    string name = readText();
    cout << "Password: ";
    string pw = readText();
    Customer c;
    if (c.signIn(name, pw)) {
        cout << "Welcome " << c.getName() << endl;
        customerMenu(c, fm);
    } else {
        cout << "Wrong username or password." << endl;
    }
}

static void adminSignIn(FileManager& fm) {
    cout << "Admin username: ";
    string name = readText();
    cout << "Password: ";
    string pw = readText();
    Admin a;
    if (a.signIn(name, pw)) {
        cout << "Welcome " << a.getName() << endl;
        adminMenu(a, fm);
    } else {
        cout << "Wrong admin username or password." << endl;
    }
}

static string findDataDir() {
    const string candidates[] = {"data/", "../data/", "../../data/"};
    for (const string& d : candidates) {
        ifstream f(d + "products.txt");
        if (f.is_open()) return d;
    }
    return "data/";
}

int main() {
    string d = findDataDir();
    FileManager fm(d + "products.txt", d + "customers.txt", d + "orders.txt", d + "admins.txt");
    fm.loadAll();

    while (true) {
        cout << "WELCOME TO OUR SUPERMARKET" << endl;
        cout << "1. Customer registration" << endl;
        cout << "2. Customer sign in" << endl;
        cout << "3. Admin sign in" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        int ch = readInt(0, 3);

        switch (ch) {
            case 1: registerCustomer(fm); break;
            case 2: customerSignIn(fm); break;
            case 3: adminSignIn(fm); break;
            case 0:
                fm.saveAll();
                cout << "Data saved successfully." << endl; 
                return 0;
        }
    }
}
