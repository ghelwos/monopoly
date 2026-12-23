#pragma once
#include <string>

class CPlayer {
private:
    int _id;
    bool _is_eliminated;
    std::string _name;
    int _money;
    int _position;
public:
    CPlayer(const std::string& name, int initial_money, int id);
};