#pragma once
#include <string>
#include <vector>
#include "Product.hpp"

// Write products to an Excel file
void writeExcel(const std::string &filename, const std::vector<Product> &products);

// Read products from an Excel file into a vector
std::vector<Product> readExcelToVector(const std::string &filename);

// Print all rows of an Excel file to stdout
void readExcel(const std::string &filename);
