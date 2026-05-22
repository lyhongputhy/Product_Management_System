#include "ExcelUtils.hpp"
#include <iostream>
#include <xlnt/xlnt.hpp>
using namespace std;

void writeExcel(const std::string &filename, const std::vector<Product> &products) {
    xlnt::workbook wb;
    auto ws = wb.active_sheet();
    ws.title("Products");

    // Header row
    ws.cell("A1").value("ID");
    ws.cell("B1").value("Name");
    ws.cell("C1").value("Category");
    ws.cell("D1").value("Price");
    ws.cell("E1").value("Quantity");

    int row = 2;
    for (const auto &p : products) {
        ws.cell("A" + to_string(row)).value(p.getId());
        ws.cell("B" + to_string(row)).value(p.getName());
        ws.cell("C" + to_string(row)).value(p.getCategory());
        ws.cell("D" + to_string(row)).value(p.getPrice());
        ws.cell("E" + to_string(row)).value(p.getQuantity());
        row++;
    }

    wb.save(filename);
    cout << "  [OK] Products saved to " << filename << endl;
}

std::vector<Product> readExcelToVector(const std::string &filename) {
    vector<Product> products;
    xlnt::workbook wb;

    try {
        wb.load(filename);
    } catch (...) {
        cout << "  [!] Could not open file: " << filename << endl;
        return products;
    }

    auto ws = wb.active_sheet();
    for (auto row : ws.rows(false)) {
        // Skip header row
        if (row[0].to_string() == "ID") continue;

        int    id       = stoi(row[0].to_string());
        string name     = row[1].to_string();
        string category = row[2].to_string();
        double price    = stod(row[3].to_string());
        int    quantity = stoi(row[4].to_string());

        products.emplace_back(id, name, category, price, quantity);
    }
    return products;
}

void readExcel(const std::string &filename) {
    xlnt::workbook wb;
    wb.load(filename);
    auto ws = wb.active_sheet();

    for (auto row : ws.rows(false)) {
        for (auto cell : row) {
            cout << cell.to_string() << "\t";
        }
        cout << endl;
    }
}
