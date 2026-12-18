//
// Created by Jayesh Gajbhar on 12/18/26.
//

#include "Order.hpp"

void Order::Fill(Quantity quantity) {
    if (quantity > remainingQuantity_) {
        throw std::logic_error(std::format("Order ({}) cannot be filled for more than remaining Quantity",
                                           GetOrderId()));
    }
    remainingQuantity_ -= quantity;
}

bool Order::isFilled() const {
    return GetRemainingQuantiy() == 0;
}
