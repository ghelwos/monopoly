#pragma once
#include "CTile.hpp"

class CCommunityChest : public CTile {
public:
    CCommunityChest();
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override;
};