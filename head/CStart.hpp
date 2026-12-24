#pragma once
#include "CTile.hpp"

class CStart : public CTile {
private:
    int _salary; // salary received when passing through the start tile
public:
    void give_salary(int player_id);
    CStart(int salary = 200); // default salary is 200
    void play(int playerId) override;
};