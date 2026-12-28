#pragma once
#include "CTile.hpp"

class CCommunityChest : public CTile {
public:
    CCommunityChest();
    bool play(std::vector<CPlayer>& players, int player_id) override;
};