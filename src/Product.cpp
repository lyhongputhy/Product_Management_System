#include "Product.hpp"

Product::Product(int id, std::string name, std::string category, double price, int quantity)
    : id(id), name(name), category(category), price(price), quantity(quantity) {}

int Product::getId() const { return id; }
std::string Product::getName() const { return name; }
std::string Product::getCategory() const { return category; }
double Product::getPrice() const { return price; }
int Product::getQuantity() const { return quantity; }

void Product::setName(const std::string& n) { name = n; }
void Product::setCategory(const std::string& c) { category = c; }
void Product::setPrice(double p) { price = p; }
void Product::setQuantity(int q) { quantity = q; }