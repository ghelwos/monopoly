#pragma once
#include "CTile.hpp"

class CChance : public CTile {
public:
    CChance();
    void play(int playerId) override;
};