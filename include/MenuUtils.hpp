#pragma once
#include <vector>
#include <string>
#include "Product.hpp"

// Render a tabulate table of products
void displayProductTable(const std::vector<Product> &products);

// Render a numbered menu using tabulate
void printMenu(const std::vector<std::string> &items);
