cmake_minimum_required(VERSION 3.29)
project(OrderBook)

set(CMAKE_CXX_STANDARD 23)

add_executable(OrderBook main.cpp
        lib/enum/enums.hpp
        lib/types.hpp
        lib/structs/LevelInfo.cpp
        lib/structs/LevelInfo.hpp
        lib/structs/OrderbookLevelInfos.cpp
        lib/structs/OrderbookLevelInfos.hpp
        lib/structs/Order.cpp
        lib/structs/Order.hpp
        lib/structs/OrderModify.cpp
        lib/structs/OrderModify.hpp
        lib/structs/TradeInfo.cpp
        lib/structs/TradeInfo.hpp
        lib/structs/Trade.cpp
        lib/structs/Trade.hpp
        lib/order_book/OrderBook.cpp
        lib/order_book/OrderBook.hpp
)
