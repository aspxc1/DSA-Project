#include "Product.h"
#include <iostream>
using namespace std;

Product::Product(const string& id, const string& name, double price, int stock, const string& category, double discount)
    : id(id), name(name), price(price), stock(stock), category(category), discount(discount) {}

string Product::getId() const {
    return id;
}

string Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

int Product::getStock() const {
    return stock;
}

string Product::getCategory() const {
    return category;
}

double Product::getDiscount() const {
    return discount;
}

double Product::getDiscountedPrice() const {
    return price * (1.0 - discount);
}

void Product::setId(const string& id) {
    this->id = id;
}

void Product::setName(const string& name) {
    this->name = name;
}

void Product::setPrice(double price) {
    this->price = price;
}

void Product::setStock(int stock) {
    this->stock = stock;
}

void Product::setCategory(const string& category) {
    this->category = category;
}

void Product::setDiscount(double discount) {
    this->discount = discount;
}

void Product::setDiscountRate(double discountRate) {
    this->discount = discountRate;
}

bool Product::increaseStock(int qty) {
    if (qty <= 0) {
        return false;
    }
    stock += qty;
    return true;
}

bool Product::decreaseStock(int qty) {
    if (qty <= 0 || stock < qty) {
        return false;
    }
    stock -= qty;
    return true;
}

void Product::display() const {
    cout << "ID: " << id
         << " | Name: " << name
         << " | Category: " << category
         << " | Price: " << price
         << " | Discount: " << (discount * 100.0) << "%"
         << " | Final Price: " << getDiscountedPrice()
         << " | Stock: " << stock << endl;
}

void Product::displayStock() const {
    cout << "ID: " << id
         << " | Name: " << name
         << " | Category: " << category
         << " | Stock: " << stock << endl;
}
