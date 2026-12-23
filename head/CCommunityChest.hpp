#pragma once
#include "CTile.hpp"

class CCommunityChest : public CTile {
private:
    std::array<std::string, 5> _sprite;
public:
    CCommunityChest();
};