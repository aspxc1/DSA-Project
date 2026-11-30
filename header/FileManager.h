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

    static LinkedList<Product> products;
    static LinkedList<Customer> customers;
    static LinkedList<Order> orders;
    static LinkedList<Admin> admins;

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

    static LinkedList<Product>& getProducts();
    static LinkedList<Customer>& getCustomers();
    static LinkedList<Order>& getOrders();
    static LinkedList<Admin>& getAdmins();
};

#endif //DSA_PROJECT_FILEMANAGER_H
