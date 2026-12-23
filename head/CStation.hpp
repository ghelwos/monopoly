#pragma once
#include "CBuyableTile.hpp"
#include <memory>

class CStation : public CBuyableTile {
private:
    std::array<int, 4> _rent_values; // rent values for 1, 2, 3, and 4 stations owned
    int _mortgage_value;
    std::shared_ptr<int> _stations_owned;
    std::array<std::string, 5> _sprite;
public:
    CStation(const std::string& name, int initial_cost, std::array<int, 4> rent_values, int mortgage_value);
    void buy(int player_id);
    ~CStation() override;
};