#include <iostream>

#include "lib/order_book/OrderBook.hpp"

int main() {
    // Simple test
    try {
        OrderBook orderBook;
        const OrderId order_id = 1;
        orderBook.AddOrder(std::make_shared<Order>(OrderType::GoodTillCancel, order_id, Side::Buy, 100, 10));
        std::cout << orderBook.Size() << "\n";
        orderBook.CancelOrder(order_id);
        std::cout << orderBook.Size() << "\n";
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
    } catch (...) {
        std::cerr << "unknown exception\n";
    }
    return 0;
}
