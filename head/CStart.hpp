#pragma once
#include "CTile.hpp"

class CStart : public CTile {
private:
    int _salary; // salary received when passing through the start tile
public:
    CStart(int salary = 200); // default salary is 200
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override;
};