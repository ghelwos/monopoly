#pragma once
#include "CTile.hpp"

class CChance : public CTile {
private:
    std::array<std::string, 5> _sprite;  
public:
    CChance();
};