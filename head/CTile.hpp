#pragma once
#include <string>
#include <array>
#define TILE_SPRITE_SIZE 5

class CTile {
private:;
    std::string _name;
    int _owner_id; // -1 if no owner

protected:
    std::array<std::string, TILE_SPRITE_SIZE> _sprite = {"+---+", "|   |", "|   |", "|   |", "+---+"};

public:
    std::string return_line_from_sprite(int id);
};