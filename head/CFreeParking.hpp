#pragma once
#include "CTile.hpp"

class CFreeParking : public CTile {
private:
    std::array<std::string, 5> _sprite;
public:
    CFreeParking();
    ~CFreeParking() override;
};