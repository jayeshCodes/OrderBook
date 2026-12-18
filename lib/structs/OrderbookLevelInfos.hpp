//
// Created by Jayesh Gajbhar on 12/18/26.
//

#ifndef ORDERBOOKLEVELINFOS_HPP
#define ORDERBOOKLEVELINFOS_HPP
#include "LevelInfo.hpp"


class OrderbookLevelInfos {
public:
    OrderbookLevelInfos(const LevelInfos &bids, const LevelInfos &asks) : bids_{bids}, asks_{asks} {
    }

    const LevelInfos &GetBids() const { return bids_; }
    const LevelInfos &GetAsks() const { return asks_; }

private:
    LevelInfos bids_;
    LevelInfos asks_;
};


#endif //ORDERBOOKLEVELINFOS_HPP
