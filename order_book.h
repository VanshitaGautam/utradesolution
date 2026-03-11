#ifndef ORDER_BOOK_H
#define ORDER_BOOK_H

#include <iostream>
#include <map>
#include <deque>
#include <unordered_map>

using namespace std;

struct Order {
    string id;
    string side;
    double price;
    int quantity;
};

class OrderBook {
private:
    map<double, deque<Order>, greater<double>> bids;
    map<double, deque<Order>> asks;

    unordered_map<string, Order> order_lookup;

public:
    void addOrder(Order order);
    void cancelOrder(string id);
    void printBook();
};

#endif