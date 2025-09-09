#include<bits/stdc++.h>
using namespace std;

struct Order{
    int order_id;
    int amount;
    string status;
};

class OrderProcessor{
private:
    vector<Order> orders;


public:
    OrderProcessor(int limit, int window) : limit(limit), window(window) {}
    // {2, 11}
    // queue {1, 2, 6}
    // limit = 2, window = 11
    // {15} timestamp = 15
    bool allow_requests(string user_id, int timestamp){
        auto &q = user_requests[user_id];
        while(!q.empty() && timestamp - q.front() >= window){
            q.pop_front();
        }

        if(q.size() < limit) {
            q.push_back(timestamp);
            return true;
        }
        return false;
    }
};

int main(){
    RateLimiter r1(3, 10);
    vector<int> requests = {1, 2, 3, 5, 11, 12, 13, 14};
    string user = "Alice";

    for (int t : requests) {
        cout << "Request at " << t << ": "
             << (r1.allow_requests(user, t) ? "Allowed" : "Blocked") << endl;
    }

    return 0;
}