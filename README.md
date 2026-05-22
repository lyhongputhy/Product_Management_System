# Product Management System

A C++17 console application for managing product inventory.

## Features

- **Admin**: View, Add, Edit, Delete, Search, Sort products, View low stock, Export/Import Excel
- **Staff**: View, Search, Sort products, View low stock
- Excel integration via **xlnt**
- Pretty console tables via **tabulate**

## Project Structure

```
ProductManagementSystem/
├── main.cpp                  # Entry point – login & menu loop
├── CMakeLists.txt
├── include/
│   ├── Product.hpp           # Product class declaration
│   ├── ExcelUtils.hpp        # Excel read/write helpers
│   └── MenuUtils.hpp         # Console table & menu helpers
└── src/
    ├── Product.cpp           # Product class implementation
    ├── ExcelUtils.cpp        # Excel read/write implementation
    └── MenuUtils.cpp         # Console table & menu implementation
```

## Build

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

## Login Credentials

| Role  | Username | Password    |
|-------|----------|-------------|
| Admin | Lyhong   | Lyhong123   |
| Staff | sreyoun  | sreyoun123  |
