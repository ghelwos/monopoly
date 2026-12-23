#pragma once
#include "CBuyableTile.hpp"
#include <memory>

class CCompany : public CBuyableTile {
    std::array<int, 2> _rent_values; // rent multiplier for 1 and 2 companies owned
    std::shared_ptr<int> _num_companies_owned; // shared pointer to the number of companies owned by the player
    std::array<std::string, 5> _sprite; // sprite for the company tile
public:
    CCompany(const std::string& name, int initial_cost, std::array<int, 2> rent_values, int mortgage_value);
};