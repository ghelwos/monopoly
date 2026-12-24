#pragma once
#include <string>
#include <array>
#include <iostream>
#define TILE_SPRITE_SIZE 5

class CTile {
protected:
    std::string _name;
    int _owner_id; // -1 if no owner
    std::array<std::string, TILE_SPRITE_SIZE> _sprite = {"+---+", "|   |", "|   |", "|   |", "+---+"};
    std::string _colour = "#FFFFFF";

public:
    std::string return_line_from_sprite(int id);
    std::array<int, 3> return_rgb();
    virtual void play(int player_id) = 0;
    std::ostream& operator<<(std::ostream& out);
};