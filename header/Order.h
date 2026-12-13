#ifndef DSA_PROJECT_ORDER_H
#define DSA_PROJECT_ORDER_H

#include <string>
using namespace std;

class Order {
private:
    string id;
    string customerId;
    int quantity;
    string product_id;
    double original_price;
    double final_price;

public:
    Order() = default;
    Order(const string& id, const string& customerId, int quantity, const string& product_id, double original_price, double final_price);

    string getId() const;
    string getCustomerId() const;
    int getQuantity() const;
    string getProductId() const;
    double getOriginalPrice() const;
    double getFinalPrice() const;

    void setId(const string& id);
    void setCustomerId(const string& customerId);
    void setQuantity(int quantity);
    void setProductId(const string& product_id);
    void setOriginalPrice(double original_price);
    void setFinalPrice(double final_price);

    bool returnItem(int qty);
    void displayReceipt() const;
    void displayOrder() const;
};

#endif //DSA_PROJECT_ORDER_H
