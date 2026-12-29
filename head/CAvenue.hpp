#pragma once
#include "CBuyableTile.hpp"
#include "CPlayer.hpp"

class CAvenue : public CBuyableTile {
    int _house_cost;
    int _house_count;
    std::array<int, 6> _rent_values; // 0: no house, 1-4: houses, 5: hotel
public:
    CAvenue(const std::string& name, int initial_cost, const std::array<int, 6>& rent_values, int mortgage_value, int house_cost, const std::string& color_group);
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override; // Returns 1 if auction needed, 0 if not.
    void updateSprite();
    void downgrade(CPlayer& player) override;
    void auction(std::vector<CPlayer>& players) override;
    int maintenanceCost(int house_fee, int hotel_fee) override;
};
