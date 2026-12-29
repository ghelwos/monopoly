#pragma once
#include "CBuyableTile.hpp"
#include <memory>

class CStation : public CBuyableTile {
private:
    std::array<int, 4> _rent_values; // rent values for 1, 2, 3, and 4 stations owned
    int _mortgage_value;
    std::shared_ptr<int> _stations_owned;
public:
    CStation(const std::string& name, int initial_cost, const std::array<int, 4>& rent_values, int mortgage_value);
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override;
    void downgrade(CPlayer& player) override;
    void auction(std::vector<CPlayer>& players) override;
};