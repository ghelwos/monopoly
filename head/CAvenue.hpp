#pragma once
#include "CBuyableTile.hpp"
#include <array>
#include <string>

class CAvenue : public CBuyableTile {
    int _house_cost;
    int _house_count;
    std::array<int, 6> _rent_values; // 0: no house, 1-4: houses, 5: hotel
    std::string _color_group;
    std::array<std::string, 5> _sprite;
public:
    CAvenue(const std::string& name, int initial_cost, std::array<int, 6> rent_values, int mortgage_value, int house_cost, const std::string& color_group);
};
