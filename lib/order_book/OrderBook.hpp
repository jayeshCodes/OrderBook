//
// Created by Jayesh Gajbhar on 12/18/26.
//

#ifndef ORDERBOOK_HPP
#define ORDERBOOK_HPP
#include <map>
#include <unordered_map>

#include "../structs/Order.hpp"
#include "../structs/OrderbookLevelInfos.hpp"
#include "../structs/OrderModify.hpp"
#include "../structs/Trade.hpp"


/**
 * Bids - sorted in descending order for best bids
 * Asks - sorted in ascending order for best asks
 * Easy O(1) access to an order based on order id
 */
class OrderBook {
private:
    struct OrderEntry {
        OrderPointer order_{nullptr};
        OrderPointers::iterator location_;
    };

    std::map<Price, OrderPointers, std::greater<Price> > bids_;
    std::map<Price, OrderPointers, std::less<Price> > asks_;
    std::unordered_map<OrderId, OrderEntry> orders_;

    bool canMatch(Side side, Price price) const;
    Trades MatchOrders();
    void CancelOrder(OrderId orderId);
    Trades MatchOrder(OrderModify order);
    std::size_t Size();
    OrderbookLevelInfos GetOrderInfos() const;

public:
    Trades AddOrder(OrderPointer order);

};


#endif //ORDERBOOK_HPP
