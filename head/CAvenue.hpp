#pragma once
#include "string"
#include "CBuyableTile.hpp"

class CAvenue : public CBuyableTile {
    int _house_cost;
    int _house_count;
    std::string _color_group;
public:
    CAvenue(int initial_cost, const std::string& name, int owner_id, int house_cost, int mortgage_value);
};
