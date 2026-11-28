#include "../header/Customer.h"
#include <iostream>
using namespace std;

Customer::Customer() : User() {}

Customer::Customer(const string& id, const string& name, const string& password)
    : User(name, password, id) {}

bool Customer::buyProduct(string id, int qty, LinkedList<Product>& products, LinkedList<Order>& orders) {
    if (qty <= 0) {
        return false;
    }

    Product* p = products.findById(id);
    if (p == nullptr) {
        return false;
    }

    if (!p->decreaseStock(qty)) {
        return false;
    }

    double original = p->getPrice() * qty;
    double finalPrice = p->getDiscountedPrice() * qty;

    Order order(orders.generateId('O'), getId(), id, qty, original, finalPrice);
    orders.append(order);

    order.displayReceipt();
    return true;
}

bool Customer::returnProduct(string orderId, int qty, LinkedList<Product>& products, LinkedList<Order>& orders) {
    if (qty <= 0) {
        return false;
    }

    Order* o = orders.findById(orderId);
    if (o == nullptr) {
        return false;
    }
    if (o->getCustomerId() != getId()) {
        return false;
    }
    if (!o->returnItem(qty)) {
        return false;
    }

    Product* p = products.findById(o->getProductId());
    if (p != nullptr) {
        p->increaseStock(qty);
    }

    return true;
}

void Customer::displayOrderReceipts(LinkedList<Order>& orders) {
    bool found = false;
    Node<Order>* curr = orders.getHead();
    while (curr != nullptr) {
        if (curr->data.getCustomerId() == getId()) {
            curr->data.displayReceipt();
            found = true;
        }
        curr = curr->next;
    }
    if (!found) {
        cout << "No orders found." << endl;
    }
}