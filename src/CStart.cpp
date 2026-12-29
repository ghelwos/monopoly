#include "CStart.hpp"

CStart::CStart(int salary) {
    _salary = salary;
    _sprite[1] = "|<--|";
}

EPlayResult CStart::play(std::vector<CPlayer>& players, int player_id) {
    std::cout << "Vous voilà sur la case départ ! Perçevez un merveilleux salaire !\n";
    players[player_id].gain(_salary);
    return nothing;
}