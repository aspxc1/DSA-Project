#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

LinkedList<Product> FileManager::products;
LinkedList<Customer> FileManager::customers;
LinkedList<Order> FileManager::orders;
LinkedList<Admin> FileManager::admins;

FileManager::FileManager(
    const string& productsFile,
    const string& customersFile,
    const string& ordersFile,
    const string& adminsFile
    ) :
    productsFile(productsFile),
    customersFile(customersFile),
    ordersFile(ordersFile),
    adminsFile(adminsFile){}

LinkedList<Product>& FileManager::getProducts() { return products; }
LinkedList<Customer>& FileManager::getCustomers() { return customers; }
LinkedList<Order>& FileManager::getOrders() { return orders; }
LinkedList<Admin>& FileManager::getAdmins() { return admins; }

void FileManager::loadProducts() {

    products.clear(); // Incase function is called twice

    ifstream in(productsFile);
    if (!in.is_open()) {
        cout << "Error: could not open " << productsFile << endl;
        return;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, name, priceString, stockString, category, discountString;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, priceString, ',');
        getline(ss, stockString, ',');
        getline(ss, category, ',');
        getline(ss, discountString, ',');

        double price = stod(priceString);
        int stock = stoi(stockString);
        double discount = stod(discountString);

        products.append(Product(id, name, price, stock, category, discount));
    }
}

void FileManager::loadCustomers() {
    customers.clear();

    ifstream in(customersFile);
    if (!in.is_open()) {
        cout << "Error: could not open " << customersFile << endl;
        return;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, name, password;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, password, ',');

        customers.append( Customer( id, name, password ) );
    }
}

void FileManager::loadOrders() {
    orders.clear();

    ifstream in(ordersFile);
    if (!in.is_open()) {
        cout << "Error: could not open " << ordersFile << endl;
        return;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, customerId, quantityStr, productId, originalPriceStr, finalPriceStr;

        getline(ss, id, ',');
        getline(ss, customerId, ',');
        getline(ss, quantityStr, ',');
        getline(ss, productId, ',');
        getline(ss, originalPriceStr, ',');
        getline(ss, finalPriceStr, ',');

        int quantity = stoi(quantityStr);
        double originalPrice = stod(originalPriceStr);
        double finalPrice = stod(finalPriceStr);

        orders.append(Order(id, customerId, quantity, productId, originalPrice, finalPrice));

    }
}

void FileManager::loadAdmins() {
    admins.clear();


    ifstream in(adminsFile);
    if (!in.is_open()) {
        cout << "Error: could not open " << adminsFile << endl;
        return;
    }
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, name, password;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, password, ',');

        admins.append( Admin( id, name, password ) );
    }
}

void FileManager::saveProducts() {
    ofstream out(productsFile);
    if (!out.is_open()) {
        cout << "Error: could not open " << productsFile << endl;
        return;
    }

    Node<Product>* current = products.getHead();

    while (current != nullptr) {
        out << current->data.getId() << ','
        << current->data.getName() << ','
        << current->data.getPrice() << ','
        << current->data.getStock()
        << ',' << current->data.getCategory() << ','
        << current->data.getDiscount() << '\n';
        current = current->next;
    }
}

void FileManager::saveCustomers() {
    ofstream out(customersFile);
    if (!out.is_open()) {
        cout << "Error: could not open " << customersFile << endl;
        return;
    }
    Node<Customer>* current = customers.getHead();
    while (current != nullptr) {
        out << current->data.getId() << ','
        << current->data.getName() << ','
        << current->data.getPassword() << '\n';
        current = current->next;
    }
}

void FileManager::saveOrders() {
    ofstream out(ordersFile);
    if (!out.is_open()) {
        cout << "Error: could not open " << ordersFile << endl;
        return;
    }
    Node<Order>* current = orders.getHead();

    while (current != nullptr) {
        out << current->data.getId() << ','
        << current->data.getCustomerId() << ','
        << current->data.getQuantity() << ',' << current->data.getProductId()
        << ',' << current->data.getOriginalPrice() << ','
        << current->data.getFinalPrice() << '\n';

        current = current->next;
    }
}

void FileManager::saveAdmins() {
    ofstream out(adminsFile);
    if (!out.is_open()) {
        cout << "Error: could not open " << adminsFile << endl;
        return;
    }
    Node<Admin>* current = admins.getHead();
    while (current != nullptr) {
        out << current->data.getId() << ','
        << current->data.getName() << ','
        << current->data.getPassword() << '\n';

        current = current->next;
    }
}

void FileManager::loadAll() {
    FileManager::loadProducts();
    FileManager::loadCustomers();
    FileManager::loadOrders();
    FileManager::loadAdmins();
}
void FileManager::saveAll() {
    FileManager::saveProducts();
    FileManager::saveCustomers();
    FileManager::saveOrders();
    FileManager::saveAdmins();
}

