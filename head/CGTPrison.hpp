#pragma once
#include "CTile.hpp"

class CGTPrison : public CTile {
public:
    CGTPrison();
    void play(int playerId) override;
    void send_to_prison(int player_id);
};