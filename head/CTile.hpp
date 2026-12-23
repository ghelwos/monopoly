#pragma once
#include <string>
#include <array>

class CTile {
private:;
    std::string _name;
    int _owner_id; // -1 if no owner

protected:
    std::array<std::string, 5> _sprite = {"+---+", "|   |", "|   |", "|   |", "+---+"};

public:
    virtual ~CTile() = default;
};