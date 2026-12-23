#pragma once
#include "CTile.hpp"
#include <memory>

class CStation : public CTile {
private:
    int _rent;
    int _mortgage_value;
    std::shared_ptr<int> _stations_owned;
public:
    CStation(int initial_cost, const std::string& name, int owner_id, int rent, int mortgage_value, int price);
    void buy(int player_id);
    ~CStation() override;
};