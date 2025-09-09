#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Product {
public:
    string name;
    double price;
    int quantity;
    Product(string n, double p, int q) : name(n), price(p), quantity(q) {}
};

class ShoppingCart {
private:
    vector<Product> cart;
public:
    void addProduct(const Product& p) {
        cart.push_back(p);
    }
    void viewCart() {
        cout << "\nShopping Cart:\n";
        if (cart.empty()) {
            cout << "Cart is empty.\n";
            return;
        }
        for (size_t i = 0; i < cart.size(); ++i) {
            cout << i+1 << ". " << cart[i].name << " | Price: $" << cart[i].price << " | Qty: " << cart[i].quantity << endl;
        }
    }
    double getTotal() {
        double total = 0;
        for (const auto& p : cart) {
            total += p.price * p.quantity;
        }
        return total;
    }
};

int main() {
    ShoppingCart cart;
    int choice;
    while (true) {
        cout << "\n1. Add Product\n2. View Cart\n3. View Total\n4. Exit\nEnter choice: ";
        cin >> choice;
        if (choice == 1) {
            string name;
            double price;
            int quantity;
            cout << "Enter product name: ";
            cin >> name;
            cout << "Enter price: ";
            cin >> price;
            cout << "Enter quantity: ";
            cin >> quantity;
            cart.addProduct(Product(name, price, quantity));
            cout << "Product added!\n";
        } else if (choice == 2) {
            cart.viewCart();
        } else if (choice == 3) {
            cout << "Total: $" << cart.getTotal() << endl;
        } else if (choice == 4) {
            cout << "Exiting...\n";
            break;
        } else {
            cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}
