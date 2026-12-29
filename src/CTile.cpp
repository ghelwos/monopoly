#include "CTile.hpp"

std::string CTile::return_line_from_sprite(int id) {
    return _sprite[id];
}

std::array<int, 3> CTile::return_rgb() {
    std::array<int, 3> res;
    res[0] = std::stoi(_colour.substr(1, 2), nullptr, 16);
    res[1] = std::stoi(_colour.substr(3, 2), nullptr, 16);
    res[2] = std::stoi(_colour.substr(5, 2), nullptr, 16);
    return res;
}

std::ostream& operator<<(std::ostream& out, const CTile& tile) {
    out << tile._name;
    return out;
}

void CTile::makeMonopoly() {
    _is_monopoly = true;
}

void CTile::makeNotMonopoly() {
    _is_monopoly = false;
}

void CTile::updateSprite(int player_id, EMovementStatus status) {
    int i;
    int j;
    switch(player_id){
        case 0: {
            i = TILE_SPRITE_SIZE - 3; 
            j = 1;
            break;
        }
        case 1: {
            i = TILE_SPRITE_SIZE - 3; 
            j = 2;
            break;
        }
        case 2: {
            i = TILE_SPRITE_SIZE - 3; 
            j = 3;
            break;
        }
        case 3: {
            i = TILE_SPRITE_SIZE - 2; 
            j = 1;
            break;
        }
        case 4: {
            i = TILE_SPRITE_SIZE - 2; 
            j = 2;
            break;
        }
        case 5: {
            i = TILE_SPRITE_SIZE - 2; 
            j = 3;
            break;
        }
    }
    if (status == arriving) {
        _sprite[i][j] = '1' + player_id;
    }
    if (status == leaving) {
        _sprite[i][j] = ' ';
    }
}

void CTile::checkMonopoly(const std::vector<std::shared_ptr<CTile>>& same_color_tiles) {
    bool should_be = _colour != "#FFFFFF" && _owner_id != -1;
    for (const auto& tile : same_color_tiles) {
        if (tile->_owner_id == -1 || tile->_owner_id != _owner_id) {
            should_be = false;
        }
    }

    _is_monopoly = should_be;
    for (const auto& tile : same_color_tiles) {
        tile->_is_monopoly = should_be;
    }
}

bool CTile::isOwner(int player_id) {
    return player_id == _owner_id;
}

void CTile::printInfos() {
    std::cout << *this << "\n";
}

void CTile::downgrade(CPlayer& player) {
    std::cout << "Absolument impossible, il doit y avoir une erreur. Tour du joueur : " << player << ".\n";
}

void CTile::auction(std::vector<CPlayer>& players) {
    std::cout << "Absolument impossible, il doit y avoir une erreur. Tour du joueur : " << players[0] << ".\n";
}

bool CTile::isMortgaged() {
    std::cout << "Absolument impossible, il doit y avoir une erreur.\n";
    return false;
}

bool CTile::buyBack(CPlayer& player) {
    std::cout << "Absolument impossible, il doit y avoir une erreur. Tour du joueur : " << player << ".\n";
    return false;
}

int CTile::maintenanceCost(int house_fee, int hotel_fee) {
    std::cout << "Absolument impossible, il doit y avoir une erreur. Tour du joueur : " << house_fee << " " << hotel_fee << ".\n";
    return 0;
}