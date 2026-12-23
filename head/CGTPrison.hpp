#pragma once
#include "CTile.hpp"

class CGTPrison : public CTile {
private:
    std::array<std::string, 5> _sprite;
public:
    CGTPrison();
    void send_to_prison(int player_id);
};