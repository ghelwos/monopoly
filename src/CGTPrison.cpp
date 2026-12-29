#include "CGTPrison.hpp"

CGTPrison::CGTPrison() {
    _sprite[1] = "|!!!|";
}

EPlayResult CGTPrison::play(std::vector<CPlayer>& players, int player_id) {
    std::cout << players[player_id] << ", allez en prison !\n";
    players[player_id].startPrisonTimer();
    return nothing;
}