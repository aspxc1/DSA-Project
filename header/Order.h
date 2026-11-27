

#ifndef DSA_PROJECT_ORDER_H
#define DSA_PROJECT_ORDER_H
class Order {
private:

public:

    string getId();

    Order() = default;

    Order(const string & id, const string & string, int quantity, const std::string & product_id, double original_price, double final_price);
};
#endif //DSA_PROJECT_ORDER_H
