#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "Product.hpp"
#include "ExcelUtils.hpp" 
#include "MenuUtils.hpp"

using namespace std;

vector<Product> products;
int nextId = 1;

void addProduct() {
    string name, category;
    double price;
    int quantity;
    cout << "  === ADD NEW PRODUCT ===" << endl;
    cout << "  Name     : "; cin.ignore(); getline(cin, name);
    cout << "  Category : "; getline(cin, category);

    do {
    cout << "  Price    : ";
    cin >> price;
    if (price < 0) {
        cout << "  [!] Error: Price cannot be negative." << endl;
    }
} while (price < 0);

    do {
    cout << "  Quantity : ";
    cin >> quantity;
    if (quantity < 0) {
        cout << "  [!] Error: Quantity cannot be negative." << endl;
    }
} while (quantity < 0);

  
    

    products.emplace_back(nextId++, name, category, price, quantity);
    cout << "  [OK] Product added!" << endl;
}

void viewAllProducts() {
    cout << "  === ALL PRODUCTS ===" << endl;
    if (products.empty()) { cout << "  No products yet." << endl; return; }
    displayProductTable(products);
}

void searchProduct() {
    cout << "  === SEARCH PRODUCT ===" << endl;
    cout << "  Enter name to search: ";
    cin.ignore();
    string keyword;
    getline(cin, keyword);

    string kwLower = keyword;
    transform(kwLower.begin(), kwLower.end(), kwLower.begin(), ::tolower);

    vector<Product> results;
    for (const auto &p : products) {
        string nameLower = p.getName();
        transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
        if (nameLower.find(kwLower) != string::npos)
            results.push_back(p);
    }

    if (results.empty()) cout << "  No product found." << endl;
    else                  displayProductTable(results);
}

void editProduct() {
    cout << "  === EDIT PRODUCT ===" << endl;
    cout << "  Enter Product ID to edit: ";
    int id; cin >> id;

    for (auto &p : products) {
        if (p.getId() == id) {
            string name, category; double price; int quantity;
            cout << "  Enter new name     : "; cin.ignore(); getline(cin, name);
            cout << "  Enter new category : "; getline(cin, category);
          do {
    cout << "  Price    : ";
    cin >> price;
    if (price < 0) {
        cout << "  [!] Error: Price cannot be negative." << endl;
    }
} while (price < 0);

    do {
    cout << "  Quantity : ";
    cin >> quantity;
    if (quantity < 0) {
        cout << "  [!] Error: Quantity cannot be negative." << endl;
    }
} while (quantity < 0);
            p.setName(name); p.setCategory(category);
            p.setPrice(price); p.setQuantity(quantity);
            cout << "  [OK] Product updated!" << endl;
            return;
        }
    }
    cout << "  [!] Product ID not found." << endl;
}

void deleteProduct() {
    cout << "  === DELETE PRODUCT ===" << endl;
    cout << "  Enter Product ID to delete: ";
    int id; cin >> id;

    for (auto it = products.begin(); it != products.end(); ++it) {
        if (it->getId() == id) {
            cout << "  Deleting: " << it->getName() << endl;
            products.erase(it);
            cout << "  [OK] Deleted!" << endl;
            return;
        }
    }
    cout << "  [!] Product ID not found." << endl;
}

void viewLowStock() {
    cout << "  === LOW STOCK (qty <= 5) ===" << endl;
    vector<Product> lowStock;
    for (const auto &p : products)
        if (p.getQuantity() <= 5) lowStock.push_back(p);

    if (lowStock.empty()) cout << "  All products have sufficient stock." << endl;
    else                  displayProductTable(lowStock);
}

void sortProducts() {
    cout << "  === SORT PRODUCTS ===" << endl;
    cout << "  1. Sort by Name"     << endl;
    cout << "  2. Sort by Price"    << endl;
    cout << "  3. Sort by Quantity" << endl;
    cout << "  Your choice: ";
    int choice; cin >> choice;

    sort(products.begin(), products.end(), [choice](const Product& a, const Product& b) {
        if (choice == 1) return a.getName() < b.getName();
        if (choice == 2) return a.getPrice() < b.getPrice();
        return a.getQuantity() < b.getQuantity();
    });

    cout << "  [OK] Sorted!" << endl;
    viewAllProducts();
}

void prefillSampleProducts() {
    products.emplace_back(nextId++, "Jasmine Rice 5kg",       "Grains & Rice",       6.50,  40);
    products.emplace_back(nextId++, "Instant Noodles (pack)", "Snacks",              0.35, 200);
    products.emplace_back(nextId++, "Coconut Milk 400ml",     "Cooking Essentials",  1.20,  60);
    products.emplace_back(nextId++, "Mineral Water 1.5L",     "Beverages",           0.50, 150);
    products.emplace_back(nextId++, "Eggs (tray of 30)",      "Dairy & Eggs",        4.80,   3);
    products.emplace_back(nextId++, "Fish Sauce 700ml",       "Cooking Essentials",  1.80,  45);
    products.emplace_back(nextId++, "Condensed Milk",         "Dairy & Eggs",        0.90,  80);
    products.emplace_back(nextId++, "Banana (bunch)",         "Fruits & Vegetables", 1.00,   5);
    products.emplace_back(nextId++, "Laundry Powder 1kg",     "Household",           2.50,   2);
    products.emplace_back(nextId++, "Shampoo 200ml",          "Personal Care",       1.75,  30);
}

int main() {
    // Attempt to load existing real data from your workbook layout on startup.
    // If the file doesn't exist yet, it falls back to your hardcoded samples cleanly.
    products = readExcelToVector("Inventory_Data.xlsx");
    if (products.empty()) {
        prefillSampleProducts();
    } else {
       
        for (const auto &p : products) {
            if (p.getId() >= nextId) nextId = p.getId() + 1;
        }
    }


    while (true) {
        
     
        cout << "\n=========================================" << endl;
        cout << "        PRODUCT MANAGEMENT SYSTEM        " << endl;
        cout << "=========================================" << endl;

         string username, password, role ="";

        cout << "  Username: ";
        cin >> username;
           
        cout << "  Password: ";
         cin >> password;
   
        if (username == "Lyhong" && password == "Lyhong123") {
            role = "admin";
            cout << "  Welcome, Manager !" ;
        } else if (username == "Da Sreyoun" && password == "sreyoun123") {
            role = "staff";
            cout << "  Welcome, " << username << "!" << endl;
        } else {
            cout << "  [!] Wrong username or password!" << endl;
            continue; 
        }

        bool sessionActive = true;
        while (sessionActive) {
      
            if (role == "admin") {
                printMenu({
                    "View All Products",
                    "Add Product",
                    "Edit Product",
                    "Delete Product",
                    "Search Product",
                    "Sort Products",
                    "View Low Stock",
                    "Save & Export to Excel (8)",
                    "Logout (0)",
                    "Exit Program (11)"
                });
            } else {
                printMenu({
                    "View All Products",
                    "Search Product",
                    "Sort Products",
                    "Logout (0)",
                    "Exit Program  (5)"
                });
            }

            cout << "  Your choice: ";
            int choice; cin >> choice;
 
            if (choice == 0) {
                cout << "  Logging out active session for " << username << "...\n";
                sessionActive = false;
                break;
            }

            if ((role == "admin" && choice == 11) || (role == "staff" && choice == 5)) {
                cout << "  Shutting down active control panels. Goodbye, " << username << "!\n";
                return 0; 
            }

            if (role == "admin") {
                switch (choice) {
                    case 1: viewAllProducts(); break;
                    case 2: addProduct();      break;
                    case 3: editProduct();     break;
                    case 4: deleteProduct();   break;
                    case 5: searchProduct();   break;
                    case 6: sortProducts();    break;
                    case 7: viewLowStock();    break;
                    case 8: writeExcel("Inventory_Data.xlsx", products); break; 
                    default: cout << "  Invalid choice." << endl;
                }
            } else {
                switch (choice) {
                    case 1: viewAllProducts(); break;
                    case 2: searchProduct();   break;
                    case 3: sortProducts();    break;
                    default: cout << "  Invalid choice." << endl;
                }
            }
        }
    }
    return 0;
}