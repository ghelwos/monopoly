#pragma once
#include "CBuyableTile.hpp"

class CCompany : public CBuyableTile {
    std::array<int, 2> _rent_values; // rent multiplier for 1 and 2 companies owned
public:
    CCompany(const std::string& name, int initial_cost, const std::array<int, 2>& rent_values, int mortgage_value);
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override;
    void downgrade(CPlayer& player) override;
    void auction(std::vector<CPlayer>& players) override;
};