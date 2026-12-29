#pragma once
#include "CTile.hpp"
#include <vector>

class CPrison : public CTile {
private:
    int _prison_fee;
    std::vector<int> _remaining_turns_in_prison; // number of turns remaining for each player in prison, -1 if not in prison
public:
    CPrison(int prison_fee);
    EPlayResult play(std::vector<CPlayer>& players, int player_id) override;
};
