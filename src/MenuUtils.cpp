#include "MenuUtils.hpp"
#include <tabulate/table.hpp>
#include <iostream>
using namespace std;
using namespace tabulate;

void displayProductTable(const std::vector<Product> &products) {
    Table table;
    table.add_row({"ID", "Name", "Category", "Price ($)", "Qty", "Status"});

    for (const auto &p : products) {
        string status = (p.getQuantity() <= 5) ? "LOW STOCK!" : "OK";
        table.add_row({
            to_string(p.getId()),
            p.getName(),
            p.getCategory(),
            to_string(p.getPrice()),
            to_string(p.getQuantity()),
            status
        });
    }

    table[0].format().font_style({FontStyle::bold});
    cout << table << endl;
}

void printMenu(const std::vector<std::string> &items) {
    Table table;
    table.add_row({"No", "Option"});
    for (size_t i = 0; i < items.size(); i++) {
        table.add_row({to_string(i + 1), items[i]});
    }
    table[0].format().font_style({FontStyle::bold});
    cout << table << endl;
}
