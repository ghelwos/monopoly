#pragma once
#include <string>

class CTile {
private:;
    std::string _name;
    int _owner_id; // -1 if no owner

public:
    virtual ~CTile() = default;
};