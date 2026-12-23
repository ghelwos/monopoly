#pragma once
#include "CTile.hpp"

class CTax : public CTile {
private:
    int _tax_amount; // amount of tax to be paid when landing on this tile
    std::array<std::string, 5> _sprite;
public:
    CTax(int tax_amount);
    void pay_tax(int player_id);
};