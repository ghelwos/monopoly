#include "CFreeParking.hpp"

CFreeParking::CFreeParking() {
    _sprite[1] = "|FRE|";
}

EPlayResult CFreeParking::play(std::vector<CPlayer>& players, int player_id) {
    std::cout << "Bienvenue au parc gratuit " << players[player_id] << ", le moment de profiter d'un peu de calme.\n";
    return nothing;
}
