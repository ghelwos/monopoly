#include "CCommunityChest.hpp"

CCommunityChest::CCommunityChest() {
    _sprite[1] = "|COM|";
}

EPlayResult CCommunityChest::play(std::vector<CPlayer>& players, int player_id) {
    std::cout << "Caisse de la communauté !\n";
    return community_chest;
}