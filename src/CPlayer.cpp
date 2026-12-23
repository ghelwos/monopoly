#include "CPlayer.hpp"

CPlayer::CPlayer(const std::string& name, int initial_money, int id) {
    _money = initial_money;
    _name = name;
    _is_eliminated = false;
    _position = 0;
    _id = id;
}