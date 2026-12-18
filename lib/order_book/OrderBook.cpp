//
// Created by Jayesh Gajbhar on 12/18/26.
//

#include "OrderBook.hpp"

#include <numeric>

bool OrderBook::canMatch(Side side, Price price) const {
    if (side == Side::Buy) {
        if (asks_.empty()) return false;
        const auto &[bestAsk, _] = *asks_.begin();
        return price >= bestAsk;
    } else if (side == Side::Sell) {
        if (bids_.empty()) return false;
        const auto &[bestBid, _] = *bids_.begin();
        return price <= bestBid;
    }
    return false;
}

Trades OrderBook::MatchOrders() {
    Trades trades;
    trades.reserve(orders_.size());
    while (true) {
        if (bids_.empty() || asks_.empty()) break;
        auto &[bidPrice, bids] = *bids_.begin();
        auto &[askPrice, asks] = *asks_.begin();

        if (bidPrice < askPrice) break;

        while (!bids.empty() && !asks.empty()) {
            auto &bid = bids.front();
            auto &ask = asks.front();

            Quantity quantity = std::min(bid->GetRemainingQuantiy(), ask->GetRemainingQuantiy());
            bid->Fill(quantity);
            ask->Fill(quantity);

            if (bid->isFilled()) {
                bids.pop_front();
                orders_.erase(bid->GetOrderId());
            }
            if (ask->isFilled()) {
                asks.pop_front();
                orders_.erase(ask->GetOrderId());
            }

            if (bids.empty()) bids_.erase(bidPrice);
            if (asks.empty()) asks_.erase(askPrice);

            trades.emplace_back(
                TradeInfo{bid->GetOrderId(), bid->GetPrice(), quantity},
                TradeInfo{ask->GetOrderId(), ask->GetPrice(), quantity}
            );
        }
    }
    if (!bids_.empty()) {
        auto &[_, bids] = *bids_.begin();
        auto &order = bids.front();
        if (order->GetOrderType() == OrderType::FillAndKill) CancelOrder(order->GetOrderId());
    }

    if (!asks_.empty()) {
        auto &[_, asks] = *asks_.begin();
        auto &order = asks.front();
        if (order->GetOrderType() == OrderType::FillAndKill) CancelOrder(order->GetOrderId());
    }

    return trades;
}

Trades OrderBook::AddOrder(OrderPointer order) {
    if (orders_.contains(order->GetOrderId())) return {};
    if (order->GetOrderType() == OrderType::FillAndKill && !canMatch(order->GetSide(), order->GetPrice())) return {};

    OrderPointers::iterator it;
    if (order->GetSide() == Side::Buy) {
        auto &orders = bids_[order->GetPrice()];
        orders.emplace_back(order);
        it = std::next(orders.begin(), orders.size() - 1);
    } else {
        auto &orders = asks_[order->GetPrice()];
        orders.emplace_back(order);
        it = std::next(orders.begin(), orders.size() - 1);
    }

    orders_.insert({order->GetOrderId(), OrderEntry{order, it}});
    return MatchOrders();
}

void OrderBook::CancelOrder(OrderId orderId) {
    if (!orders_.contains(orderId)) return;
    const auto &[order, orderIterator] = orders_.at(orderId);
    orders_.erase(orderId);

    if (order->GetSide() == Side::Sell) {
        auto price = order->GetPrice();
        auto &orders = asks_.at(price);
        orders.erase(orderIterator);
        if (orders.empty()) asks_.erase(price);
    } else {
        auto price = order->GetPrice();
        auto &orders = bids_.at(price);
        orders.erase(orderIterator);
        if (orders.empty()) bids_.erase(price);
    }
}

Trades OrderBook::MatchOrder(OrderModify order) {
    if (!orders_.contains(order.GetOrderId())) return {};
    const auto &[existingOrder, _] = orders_.at(order.GetOrderId());
    CancelOrder(order.GetOrderId());
    return AddOrder(order.ToOrderPointer(existingOrder->GetOrderType()));
}

std::size_t OrderBook::Size() {
    return orders_.size();
}

OrderbookLevelInfos OrderBook::GetOrderInfos() const {
    LevelInfos bidInfos, askInfos;
    bidInfos.reserve(orders_.size());
    askInfos.reserve(orders_.size());

    auto CreateLevelInfos = [](Price price, const OrderPointers &orders) {
        return LevelInfo(price, std::accumulate(orders.begin(), orders.end(), (Quantity) 0,
                                                [](std::size_t runningSum, const OrderPointer &order) {
                                                    return runningSum + order->GetRemainingQuantiy();
                                                }));
    };
    for (const auto &[price, orders]: bids_)
        bidInfos.push_back(CreateLevelInfos(price, orders));

    for (const auto &[price, orders]: asks_)
        askInfos.push_back(CreateLevelInfos(price, orders));

    return OrderbookLevelInfos{bidInfos, askInfos};
}
