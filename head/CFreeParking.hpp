#pragma once
#include "CTile.hpp"

class CFreeParking : public CTile {
public:
    CFreeParking();
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override;
};