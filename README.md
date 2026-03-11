# Limit Order Book

## Design

This project implements an in-memory limit order book supporting
BUY, SELL, MARKET orders and cancellation.

The book maintains two sides:

Bids (buyers)
Asks (sellers)

Orders are matched using price-time priority.

## Data Structures

std::map<double, deque<Order>>

Map keeps price sorted
Deque maintains FIFO for time priority.

## Algorithm

1. When BUY arrives:
   Match with lowest ASK

2. When SELL arrives:
   Match with highest BID

3. Trades executed until:
   - order filled
   - no price cross

## Complexity

Insert: O(log N)
Match: O(K)

Where K = number of matched orders.

## Build
