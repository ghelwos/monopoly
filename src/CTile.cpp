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