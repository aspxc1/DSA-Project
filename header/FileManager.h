#ifndef DSA_PROJECT_FILEMANAGER_H
#define DSA_PROJECT_FILEMANAGER_H

#include <string>
#include "LinkedList.h"
#include "Product.h"
#include "Customer.h"
#include "Order.h"
#include "Admin.h"

class Customer;
class Admin;
class Order;
class Product;
using namespace std;

class FileManager {
    private:

    LinkedList<Product> products;
    LinkedList<Customer> customers;
    LinkedList<Order> orders;
    LinkedList<Admin> admins;

    string productsFile;
    string customersFile;
    string ordersFile;
    string adminsFile;

    void loadProducts();
    void loadCustomers();
    void loadOrders();
    void loadAdmins();

    void saveProducts();
    void saveCustomers();
    void saveOrders();
    void saveAdmins();


    public:

    FileManager(
        const string& productsFile = "data/products.txt",
        const string& customersFile = "data/customers.txt",
        const string& ordersFile = "data/orders.txt",
        const string& adminsFile = "data/admins.txt");

    void loadAll();
    void saveAll();

    LinkedList<Product>& getProducts();
    LinkedList<Customer>& getCustomers();
    LinkedList<Order>& getOrders();
    LinkedList<Admin>& getAdmins();
};

#endif //DSA_PROJECT_FILEMANAGER_H
