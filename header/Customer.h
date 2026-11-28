//
// Created by asere on 11/27/2026.
//

#ifndef DSA_PROJECT_CUSTOMER_H
#define DSA_PROJECT_CUSTOMER_H

using namespace std;
#include <string>
#include "User.h"
#include "Product.h"
#include "Order.h"
#include "LinkedList.h"

class Customer : public User {
private:

public:

    Customer();

    Customer(const string & id, const string & name, const string & password);

    bool buyProduct(string id, int qty, LinkedList<Product>& products, LinkedList<Order>& orders);

    bool returnProduct(string orderId, int qty, LinkedList<Product>& products, LinkedList<Order>& orders);

    void displayOrderReceipts(LinkedList<Order>& orders);
};
#endif //DSA_PROJECT_CUSTOMER_H
