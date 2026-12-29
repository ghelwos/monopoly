#pragma once
#include "CTile.hpp"

class CChance : public CTile {
public:
    CChance();
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override;
};