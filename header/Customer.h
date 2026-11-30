//
// Created by asere on 11/27/2026.
//

#ifndef DSA_PROJECT_CUSTOMER_H
#define DSA_PROJECT_CUSTOMER_H

using namespace std;
#include <string>
#include "User.h"

class Customer : public User {
public:

    Customer();

    Customer(const string & id, const string & name, const string & password);

    bool buyProduct(string id, int qty);

    bool returnProduct(string orderId, int qty);

    void displayOrderReceipts();
};
#endif //DSA_PROJECT_CUSTOMER_H
