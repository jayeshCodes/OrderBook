//
// Created by Jayesh Gajbhar on 12/18/26.
//

#ifndef TRADE_HPP
#define TRADE_HPP
#include "TradeInfo.hpp"


class Trade {
public:
    Trade(const TradeInfo &bidTrade, const TradeInfo &askTrade)
        : bidTrade_{bidTrade},
          askTrade_{askTrade} {
    }

    [[nodiscard]] const TradeInfo &GetBidTrade() const { return bidTrade_; }
    [[nodiscard]] const TradeInfo &GetAskTrade() const { return askTrade_; }

private:
    const TradeInfo &bidTrade_;
    const TradeInfo &askTrade_;
};

using Trades = std::vector<Trade>;

#endif //TRADE_HPP
