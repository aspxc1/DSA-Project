
#ifndef DSA_PROJECT_PRODUCT_H
#define DSA_PROJECT_PRODUCT_H
class Product {
private:

public:

    string getId();

    Product() = default;

    Product(const string & id, const string & name, double price, int stock, const string & string, double discount);
};
#endif //DSA_PROJECT_PRODUCT_H
