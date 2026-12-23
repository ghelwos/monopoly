#pragma once
#include "CTile.hpp"
#include <vector>

class CPrison : public CTile {
private:
    int _prison_fee;
    std::vector<int> _remaining_turns_in_prison; // number of turns remaining for each player in prison, -1 if not in prison
    std::array<std::string, 5> _sprite;
public:
    CPrison(int prison_fee);
    void reset_remaining_turns(int player_id);
    void decrement_remaining_turns(int player_id);
    void start_turn_in_prison(int player_id);
};
