#include "CPrison.hpp"

CPrison::CPrison(int prison_fee) {
    _prison_fee = prison_fee;
    _remaining_turns_in_prison = std::vector<int>(6, -1);
    _sprite[1] = "| P |";
}

EPlayResult CPrison::play(std::vector<CPlayer>& players, int player_id) {
    if (players[player_id].isInPrison()) {
        players[player_id].spendTurnInPrison();
    }
    else {
        std::cout << "Bienvenue en prison " << players[player_id] << ", simple visite !\n";
    }
    return nothing;
}