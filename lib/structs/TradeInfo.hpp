//
// Created by Jayesh Gajbhar on 12/18/26.
//

#ifndef TRADEINFO_HPP
#define TRADEINFO_HPP
#include "../types.hpp"


struct TradeInfo {
    OrderId orderId_;
    Price price_;
    Quantity quantity_;
};

#endif //TRADEINFO_HPP
