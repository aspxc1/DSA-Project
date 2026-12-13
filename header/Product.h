#ifndef DSA_PROJECT_PRODUCT_H
#define DSA_PROJECT_PRODUCT_H

#include <string>
using namespace std;

class Product {
private:
    string id;
    string name;
    double price;
    int stock;
    string category;
    double discount;

public:
    Product() = default;
    Product(const string& id, const string& name, double price, int stock, const string& category, double discount);

    string getId() const;
    string getName() const;
    double getPrice() const;
    int getStock() const;
    string getCategory() const;
    double getDiscount() const;
    double getDiscountedPrice() const;

    void setId(const string& id);
    void setName(const string& name);
    void setPrice(double price);
    void setStock(int stock);
    void setCategory(const string& category);
    void setDiscount(double discount);
    void setDiscountRate(double discountRate);

    bool increaseStock(int qty);
    bool decreaseStock(int qty);

    void display() const;
    void displayStock() const;
};

#endif //DSA_PROJECT_PRODUCT_H
