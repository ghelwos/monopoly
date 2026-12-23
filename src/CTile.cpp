#include "CTile.hpp"

std::string CTile::return_line_from_sprite(int id) {
    return _sprite[id];
}

std::array<int, 3> CTile::return_rgb() {
    std::array<int, 3> res;
    res[0] = std::stoi(_colour.substr(0, 2), nullptr, 16);
    res[1] = std::stoi(_colour.substr(2, 2), nullptr, 16);
    res[2] = std::stoi(_colour.substr(4, 2), nullptr, 16);
    return res;
}