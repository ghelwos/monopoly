#pragma once
#include "CTile.hpp"
#include <memory>
#include <array>

class CStation : public CTile {
private:
    std::array<int, 4> _rent_values; // rent values for 1, 2, 3, and 4 stations owned
    int _mortgage_value;
    std::shared_ptr<int> _stations_owned;
public:
    CStation(const std::string& name, int initial_cost, std::array<int, 4> rent_values, int mortgage_value);
    void buy(int player_id);
    ~CStation() override;
};