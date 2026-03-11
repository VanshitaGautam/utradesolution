#include "order_book.h"
#include <sstream>

int main() {

    OrderBook book;
    string line;

    while(getline(cin, line)) {

        if(line.empty())
            continue;

        if(line.find("CANCEL") == 0) {

            string id;
            stringstream ss(line);
            string cmd;

            ss >> cmd >> id;

            book.cancelOrder(id);
        }

        else {

            Order order;

            stringstream ss(line);

            ss >> order.id
               >> order.side
               >> order.price
               >> order.quantity;

            book.addOrder(order);
        }
    }

    book.printBook();
}