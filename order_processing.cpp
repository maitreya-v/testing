#include <iostream>
#include <string>
#include<bits/stdc++.h>
using namespace std;

class Product {
private:
    int id;
    string name;
    int quantity;
    double price;

public:
    Product(int id, string name, int quantity, double price)
        : id(id), name(name), quantity(quantity), price(price) {}

    int getId() const { return id; }
    string getName() const { return name; }
    int getQuantity() const { return quantity; }
    double getPrice() const { return price; }

    void setQuantity(int q) { quantity = q; }
    void setPrice(double p) { price = p; }

    void display() const {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Quantity: " << quantity
             << " | Price: $" << price << endl;
    }
};

class Order {
private:
    int orderId;
    vector<Product> order;

public:
    Order(int id) : orderId(id){}

    void addProduct(Product p){
        order.push_back(p);
    }

    double getTotal() const{
        double sum = 0;
        for(auto &x: order){
            sum += x.getPrice() * x.getQuantity();
        }
        return sum;
    }

    void displayOrder() const {
        cout << "\nOrder ID: " << orderId << endl;
        for (auto& p : order) {
            p.display();
        }
        cout << "Total: $" << getTotal() << endl;
    }
};

int main(){
    Product product1(1, "Tshirts", 20, 99.99);
    Product p2(2, "Pants", 100, 60.00);
    Product p3(3, "Caps", 50, 20.00);

    Order order(101);
    order.addProduct(p1);
    order.addProduct(p2);
    order.displayOrder();
    return 0;
}