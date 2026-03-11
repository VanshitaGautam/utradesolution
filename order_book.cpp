#include "order_book.h"

void OrderBook::addOrder(Order order) {

    if(order.side == "BUY") {

        while(order.quantity > 0 && !asks.empty()) {

            auto bestAsk = asks.begin();

            if(order.price != 0 && order.price < bestAsk->first)
                break;

            Order &sellOrder = bestAsk->second.front();

            int tradeQty = min(order.quantity, sellOrder.quantity);

            cout << "TRADE "
                 << order.id << " "
                 << sellOrder.id << " "
                 << bestAsk->first << " "
                 << tradeQty << endl;

            order.quantity -= tradeQty;
            sellOrder.quantity -= tradeQty;

            if(sellOrder.quantity == 0) {
                order_lookup.erase(sellOrder.id);
                bestAsk->second.pop_front();
            }

            if(bestAsk->second.empty())
                asks.erase(bestAsk);
        }

        if(order.quantity > 0 && order.price != 0) {
            bids[order.price].push_back(order);
            order_lookup[order.id] = order;
        }
    }

    else {

        while(order.quantity > 0 && !bids.empty()) {

            auto bestBid = bids.begin();

            if(order.price != 0 && order.price > bestBid->first)
                break;

            Order &buyOrder = bestBid->second.front();

            int tradeQty = min(order.quantity, buyOrder.quantity);

            cout << "TRADE "
                 << buyOrder.id << " "
                 << order.id << " "
                 << bestBid->first << " "
                 << tradeQty << endl;

            order.quantity -= tradeQty;
            buyOrder.quantity -= tradeQty;

            if(buyOrder.quantity == 0) {
                order_lookup.erase(buyOrder.id);
                bestBid->second.pop_front();
            }

            if(bestBid->second.empty())
                bids.erase(bestBid);
        }

        if(order.quantity > 0 && order.price != 0) {
            asks[order.price].push_back(order);
            order_lookup[order.id] = order;
        }
    }
}

void OrderBook::cancelOrder(string id) {

    if(order_lookup.find(id) == order_lookup.end())
        return;

    Order order = order_lookup[id];

    if(order.side == "BUY") {

        auto &q = bids[order.price];

        for(auto it = q.begin(); it != q.end(); ++it) {
            if(it->id == id) {
                q.erase(it);
                break;
            }
        }

        if(q.empty())
            bids.erase(order.price);
    }

    else {

        auto &q = asks[order.price];

        for(auto it = q.begin(); it != q.end(); ++it) {
            if(it->id == id) {
                q.erase(it);
                break;
            }
        }

        if(q.empty())
            asks.erase(order.price);
    }

    order_lookup.erase(id);
}

void OrderBook::printBook() {

    cout << "--- Book ---" << endl;

    int count = 0;

    for(auto &it : asks) {

        int total = 0;
        for(auto &o : it.second)
            total += o.quantity;

        cout << "ASK: " << it.first << " x " << total << endl;

        if(++count == 5) break;
    }

    count = 0;

    for(auto &it : bids) {

        int total = 0;
        for(auto &o : it.second)
            total += o.quantity;

        cout << "BID: " << it.first << " x " << total << endl;

        if(++count == 5) break;
    }
}