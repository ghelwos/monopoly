#pragma once
#include "CTile.hpp"

class CChance : public CTile {
public:
    CChance();
    bool play(std::vector<CPlayer>& players, int player_id) override;
};