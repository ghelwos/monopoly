#pragma once
#include "CPlayer.hpp"
#include "CTile.hpp"
#include <memory>
#include <vector>

class CGameManager {
private:
    std::vector<CPlayer> _players;
    std::vector<std::shared_ptr<CTile>> _board;
public:
    CGameManager(const std::vector<CPlayer>& players, const std::vector<std::shared_ptr<CTile>>& board);
    void printBoard();
    void startGame();
};