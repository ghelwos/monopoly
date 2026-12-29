#include "CTax.hpp"

CTax::CTax(int tax_amount) {
    _tax_amount = tax_amount;
    _sprite[1]= "|TAX|";
}

EPlayResult CTax::play(std::vector<CPlayer>& players, int player_id) {
    std::cout << players[player_id] << " doit passer à la caisse ! Payez " << _tax_amount << " euros.\n";
    players[player_id].pay(_tax_amount);
    return nothing;
}