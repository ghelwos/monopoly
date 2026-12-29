#pragma once
#include "CTile.hpp"

class CGTPrison : public CTile {
public:
    CGTPrison();
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override;
};