#pragma once
#include "CTile.hpp"

class CGTPrison : public CTile {
public:
    CGTPrison();
    void send_to_prison(int player_id);
};