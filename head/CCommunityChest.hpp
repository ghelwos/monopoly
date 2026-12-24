#pragma once
#include "CTile.hpp"

class CCommunityChest : public CTile {
public:
    CCommunityChest();
    void play(int playerId) override;
};