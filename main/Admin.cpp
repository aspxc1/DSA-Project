#include "../header/Admin.h"
#include "../header/FileManager.h"
#include <iostream>
using namespace std;

Admin::Admin() : User() {}

Admin::Admin(const string& id, const string& name, const string& password)
    : User(id, name, password) {}

bool Admin::delProduct(const string& id) {
    if (id.empty()) {
        cout << "Invalid ID." << endl;
        return false;
    }
    if (!FileManager::getProducts().removeById(id)) {
        cout << "Product not found." << endl;
        return false;
    }
    cout << "Product deleted." << endl;
    return true;
}

void Admin::addProduct(const string& name, const double& price, const int& stock, const string& category) {
    if (name.empty() || price <= 0 || stock < 0 || category.empty()) {
        cout << "Invalid product details." << endl;
        return;
    }
    LinkedList<Product>& products = FileManager::getProducts();
    string newId = products.generateId('P');
    Product newProduct(newId, name, price, stock, category, 0.0); // Discount Rate is initialized to 0.0
    products.append(newProduct);
    cout << "Added product ID: " << newId << endl;
}

void Admin::lowStockReport(int qty) const {
    if (qty < 0) {
        cout << "Invalid quantity." << endl;
        return;
    }
    bool found = false;
    Node<Product>* current = FileManager::getProducts().getHead();
    while (current != nullptr) {
        if (current->data.getStock() < qty) {
            current->data.displayStock();
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        cout << "No low-stock products." << endl;
    }
}

bool Admin::modifyProduct(const string& id, const string& name, const double& price,
                          const int& stock, const string& category) {
    if (id.empty() || name.empty() || price <= 0 || stock < 0 || category.empty()) {
        cout << "Invalid product details." << endl;
        return false;
    }
    Product* p = FileManager::getProducts().findById(id);
    if (p == nullptr) {
        cout << "Product not found." << endl;
        return false;
    }
    p->setName(name);
    p->setPrice(price);
    p->setStock(stock);
    p->setCategory(category);
    cout << "Product updated." << endl;
    return true;
}

void Admin::customerOrderReport(const string& customerId) const {
    if (customerId.empty()) {
        cout << "Invalid customer ID." << endl;
        return;
    }
    Node<Order>* current = FileManager::getOrders().getHead();
    int orderCount = 0;
    while (current != nullptr) {
        if (current->data.getCustomerId() == customerId) {
            current->data.displayOrder();
            orderCount++;
        }
        current = current->next;
    }
    cout << "Orders for " << customerId << ": " << orderCount << endl;
}

bool Admin::applyCategoryDiscount(const string& category, double discountRate) {
    if (category.empty() || discountRate < 0.0 || discountRate > 1.0) {
        cout << "Invalid input." << endl;
        return false;
    }
    Node<Product>* current = FileManager::getProducts().getHead();
    int updatedCount = 0;
    while (current != nullptr) {
        if (current->data.getCategory() == category) {
            current->data.setDiscountRate(discountRate);
            updatedCount++;
        }
        current = current->next;
    }
    cout << "Updated " << updatedCount << " product(s)." << endl;
    return updatedCount > 0;
}
