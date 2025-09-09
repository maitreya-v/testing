#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Product class
class Product {
private:
    int id;
    string name;
    double price;
    int quantity;

public:
    Product(int id, string name, double price, int quantity)
        : id(id), name(name), price(price), quantity(quantity) {}

    void display() const {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Price: $" << price
             << " | Quantity: " << quantity << endl;
    }
};

// Pagination class
class Pagination {
private:
    vector<Product> products;
    int pageSize;

public:
    Pagination(int pageSize) : pageSize(pageSize) {}

    void addProduct(const Product& p) {
        products.push_back(p);
    }

    void displayPage(int pageNumber) const {
        int totalPages = (products.size() + pageSize - 1) / pageSize;

        if (pageNumber < 1 || pageNumber > totalPages) {
            cout << "Invalid page number. Total pages: " << totalPages << endl;
            return;
        }

        int start = (pageNumber - 1) * pageSize;    
        //  if pageNumber = 1, pageSize = 3, then start = 0
        int end = min(start + pageSize, (int)products.size());
        //  if pageNumber = 2, pageSize = 3, then end = min(6, 6) = 6

        cout << "\n--- Page " << pageNumber << " of " << totalPages << " ---\n";
        for (int i = start; i < end; i++) {
            products[i].display();
        }
    }

    int getTotalPages() const {
        return (products.size() + pageSize - 1) / pageSize;
    }
};

// Main function
int main() {
    Pagination paginator(3); // 3 products per page

    // Add products
    paginator.addProduct(Product(1, "Laptop", 1200.99, 5));
    paginator.addProduct(Product(2, "Phone", 799.49, 10));
    paginator.addProduct(Product(3, "Tablet", 400.75, 7));
    paginator.addProduct(Product(4, "Monitor", 250.60, 4));
    paginator.addProduct(Product(5, "Keyboard", 49.99, 15));
    paginator.addProduct(Product(6, "Mouse", 29.99, 25));

    // Show pages
    int choice;
    do {
        cout << "\nEnter page number (1-" << paginator.getTotalPages() << ", 0 to exit): ";
        cin >> choice;
        if (choice != 0) {
            paginator.displayPage(choice);
        }
    } while (choice != 0);

    return 0;
}
