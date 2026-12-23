#include "CGameManager.hpp"
#include <iostream>
#define TILE_SPRITE_SIZE 5

CGameManager::CGameManager(const std::vector<CPlayer>& players, const std::vector<std::shared_ptr<CTile>>& board) {  
    _players = players;
    _board = board;
}

void CGameManager::printBoard() {
}