#pragma once
#include "CTile.hpp"

class CFreeParking : public CTile {
public:
    CFreeParking();
    void play(int playerId) override;
};