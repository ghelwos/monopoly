#pragma once
#include "CTile.hpp"

class CTax : public CTile {
private:
    int _tax_amount; // amount of tax to be paid when landing on this tile
public:
    CTax(int tax_amount);
    EPlayResult play(std::vector<CPlayer>& players, int player_id);
};