//
// Created by Jayesh Gajbhar on 12/18/26.
//

#ifndef LEVELINFO_HPP
#define LEVELINFO_HPP
#include "../types.hpp"


struct LevelInfo {
    Price price_;
    Quantity quantity_;
};

using LevelInfos = std::vector<LevelInfo>;

#endif //LEVELINFO_HPP
