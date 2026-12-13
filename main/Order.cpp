#include "Order.h"
#include <iostream>
using namespace std;

Order::Order(const string& id, const string& customerId, int quantity, const string& product_id, double original_price, double final_price)
    : id(id), customerId(customerId), quantity(quantity), product_id(product_id), original_price(original_price), final_price(final_price) {}

string Order::getId() const {
    return id;
}

string Order::getCustomerId() const {
    return customerId;
}

int Order::getQuantity() const {
    return quantity;
}

string Order::getProductId() const {
    return product_id;
}

double Order::getOriginalPrice() const {
    return original_price;
}

double Order::getFinalPrice() const {
    return final_price;
}

void Order::setId(const string& id) {
    this->id = id;
}

void Order::setCustomerId(const string& customerId) {
    this->customerId = customerId;
}

void Order::setQuantity(int quantity) {
    this->quantity = quantity;
}

void Order::setProductId(const string& product_id) {
    this->product_id = product_id;
}

void Order::setOriginalPrice(double original_price) {
    this->original_price = original_price;
}

void Order::setFinalPrice(double final_price) {
    this->final_price = final_price;
}

bool Order::returnItem(int qty) {
    if (qty <= 0 || qty > quantity) {
        return false;
    }

    double unitOriginal = (quantity > 0) ? (original_price / quantity) : 0.0;
    double unitFinal = (quantity > 0) ? (final_price / quantity) : 0.0;

    quantity -= qty;
    original_price = unitOriginal * quantity;
    final_price = unitFinal * quantity;
    return true;
}

void Order::displayReceipt() const {
    cout << "Order ID: " << id
         << " | Customer ID: " << customerId
         << " | Product ID: " << product_id
         << " | Qty: " << quantity
         << " | Original Total: " << original_price
         << " | Final Total: " << final_price << endl;
}

void Order::displayOrder() const {
    displayReceipt();
}
