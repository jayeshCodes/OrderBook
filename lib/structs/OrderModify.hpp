//
// Created by Jayesh Gajbhar on 12/18/26.
//

#ifndef ORDERMODIFY_HPP
#define ORDERMODIFY_HPP
#include "Order.hpp"
#include "../types.hpp"
#include "../enum/enums.hpp"


class OrderModify {
public:
    OrderModify(OrderId orderId, Side side, Price price, Quantity quantity)
        : orderId_{orderId},
          side_{side},
          price_{price},
          quantity_{quantity} {
    }

    [[nodiscard]] OrderId GetOrderId() const { return orderId_; }
    [[nodiscard]] Side GetSide() const { return side_; }
    [[nodiscard]] Price GetPrice() const { return price_; }
    [[nodiscard]] Quantity GetQuantity() const { return quantity_; }

    [[nodiscard]] OrderPointer ToOrderPointer(OrderType type) const {
        return std::make_shared<Order>(type, GetOrderId(), GetSide(), GetPrice(), GetQuantity());
    }

private:
    OrderId orderId_;
    Side side_;
    Price price_;
    Quantity quantity_;
};


#endif //ORDERMODIFY_HPP
