#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <string>

class Product {
private:
    int id;
    std::string name;
    std::string category;
    double price;
    int quantity;

public:
    Product(int id, std::string name, std::string category, double price, int quantity);

    int getId() const;
    std::string getName() const;
    std::string getCategory() const;
    double getPrice() const;
    int getQuantity() const;

    void setName(const std::string& n);
    void setCategory(const std::string& c);
    void setPrice(double p);
    void setQuantity(int q);
};

#endif