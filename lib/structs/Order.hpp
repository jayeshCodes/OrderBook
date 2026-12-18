//
// Created by Jayesh Gajbhar on 12/18/26.
//

#ifndef ORDER_HPP
#define ORDER_HPP
#include <list>
#include <format>

#include "../types.hpp"
#include "../enum/enums.hpp"


class Order {
public:
    Order(OrderType orderType, OrderId orderId, Side side, Price price, Quantity quantity)
        : orderType_{orderType},
          orderId_{orderId},
          side_{side},
          price_{price},
          initialQuantity_{quantity},
          remainingQuantity_{quantity} {
    }

    [[nodiscard]] OrderId GetOrderId() const { return orderId_; };
    [[nodiscard]] Side GetSide() const { return side_; }
    [[nodiscard]] Price GetPrice() const { return price_; }
    [[nodiscard]] Quantity GetInitialQuantity() const { return initialQuantity_; }
    [[nodiscard]] Quantity GetRemainingQuantiy() const { return remainingQuantity_; }
    [[nodiscard]] OrderType GetOrderType() const { return orderType_; }
    [[nodiscard]] Quantity GetFillQuantity() const { return GetInitialQuantity() - GetRemainingQuantiy(); }

    void Fill(Quantity quantity) {
        if (quantity > remainingQuantity_) {
            throw std::logic_error(std::format("Order ({}) cannot be filled for more than remaining Quantity",
                                               GetOrderId()));
        }
        remainingQuantity_ -= quantity;
    }

private:
    OrderType orderType_;
    OrderId orderId_;
    Side side_;
    Price price_;
    Quantity initialQuantity_;
    Quantity remainingQuantity_;
};

using OrderPointer = std::shared_ptr<Order>;
using OrderPointers = std::list<OrderPointer>;


#endif //ORDER_HPP
