#pragma once
#include "CTile.hpp"

class CStart : public CTile {
private:
    int _salary; // salary received when passing through the start tile
    std::array<std::string, 5> _sprite;
public:
    void give_salary(int player_id);
    CStart(int salary = 200); // default salary is 200
};