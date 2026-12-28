#pragma once
#include "CTile.hpp"

class CFreeParking : public CTile {
public:
    CFreeParking();
    bool play(std::vector<CPlayer>& players, int player_id) override;
};