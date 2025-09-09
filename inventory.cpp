#include <bits/stdc++.h>
using namespace std;

class Product {
private:
    int id;
    string name;
    double price;
    int quantity;

public:
    Product() : id(0), name(""), price(0.0), quantity(0) {} // default constructor

    Product(int id, string name, double price, int qty = 0)
        : id(id), name(name), price(price), quantity(qty) {}

    void addStock(int qty) {
        quantity += qty;
    }

    bool removeStock(int qty) {
        if (qty > quantity) return false;
        quantity -= qty;
        return true;
    }

    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
};

class Inventory {
private:
    unordered_map<int, Product> products;

public:
    void addProduct(Product p) {
        products[p.getId()] = p;
    }

    bool sellProduct(int productId, int qty) {
        if (products.count(productId)) {
            return products[productId].removeStock(qty);
        }
        return false;
    }

    void addStock(int productId, int qty) {
        if (products.count(productId)) products[productId].addStock(qty);
    }

    void displayInventory() {
        for (auto &entry : products) { // no structured bindings
            auto &p = entry.second;
            cout << p.getName() << " | Qty: " << p.getQuantity()
                 << " | Price: " << p.getPrice() << endl;
        }
    }
};

int main() {
    Inventory inv;
    Product p1(101, "T-shirt", 100.00, 50);
    Product p2(102, "Pants", 50.00, 30);

    inv.addProduct(p1);
    inv.addProduct(p2);

    inv.displayInventory();

    cout << "Selling 5 T-shirts..." << endl;
    inv.sellProduct(101, 5);

    inv.displayInventory();
    return 0;
}
