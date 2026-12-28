#pragma once
#include "CTile.hpp"

class CGTPrison : public CTile {
public:
    CGTPrison();
    bool play(std::vector<CPlayer>& players, int player_id) override;
};