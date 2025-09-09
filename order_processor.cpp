#include<bits/stdc++.h>
using namespace std;

struct Order{
    int order_id;
    int amount;
    int quantity;
    string status;
};

class OrderProcessor{
private:
    vector<Order> orders;

public:
    double total_revenue(vector<Order> &orders){
        double ans = 0;
        for(auto &order : orders){
            ans += order.amount * order.quantity;
        }
        return ans;
    }

    vector<int> pending_orders(vector<Order> &orders){
        vector<int> pending;
        for(auto order: orders){
            if(order.status == "pending"){
                pending.push_back(order.order_id);
            }
        }
        return pending;
    }
};
// total revenue of paid orders
//  return list of pending orders

int main(){    
    Order o1 = {1, 100, 2, "paid"};
    Order o2 = {2, 15, 5, "pending"};
    Order o3 = {3, 11, 10, "pending"};
    vector<Order> orders = {o1, o2, o3};
    // 110 + 75 + 200
    OrderProcessor orderprocessor;
    vector<int> pending = orderprocessor.pending_orders(orders);
    for(auto id: pending){
        cout<<id<<endl;
    }
    // for(auto &x : pending){
        // cout<<
    // }
    return 0;
}