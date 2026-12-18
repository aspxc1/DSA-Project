#ifndef DSA_PROJECT_ADMIN_H
#define DSA_PROJECT_ADMIN_H

using namespace std;
#include <string>
#include "User.h"

class Admin : public User {
public:
    Admin();
    Admin(const string& id, const string& name, const string& password);

    double findDiscountByCategory(const string& Category);
    bool delProduct(const string& id);
    void addProduct(const string& name, const double& price, const int& stock, const string& category);
    void lowStockReport(int qty) const;
    bool modifyProduct(const string& id, const string& name, const double& price,
                       const int& stock, const string& category);
    void customerOrderReport(const string& customerId) const;
    bool applyCategoryDiscount(const string& category, double discountRate);
};

#endif // DSA_PROJECT_ADMIN_H


