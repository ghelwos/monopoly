#pragma once
#include "CTile.hpp"

class CBuyableTile : public CTile {
protected:
    int _initial_cost;
    int _mortgage_value;
    bool _is_mortgaged;
public:
    CBuyableTile(int initial_cost, const std::string& name, int owner_id, int mortgage_value);
    void mortgage();
    int unmortgage(); // Unmortgages property and returns value that should be earned by the player.
    void printInfos() override;
    bool isMortgaged() override;
    virtual void downgrade(CPlayer& player) override;
    bool buyBack(CPlayer& player) override;
};